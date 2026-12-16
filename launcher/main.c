/* SPDX-License-Identifier: MIT */
/*
 * websdl-launcher, M0 stub: proves the display and input path on a device.
 *
 * It fills the screen with one colour, logs every touch event and draws a
 * marker where the screen is being touched. Rendering is on demand: the
 * screen is only redrawn after something changed.
 */
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include <SDL3/SDL.h>

#include "websdl/websdl.h"

#define MARKER_SIZE 32.0f
#define MAX_FINGERS 10

struct touch_point {
	SDL_FingerID id;
	float x, y; /* pixels */
	bool active;
};

struct launcher {
	SDL_Window *window;
	SDL_Renderer *renderer;
	int width, height;
	Uint8 r, g, b;
	struct touch_point points[MAX_FINGERS];
	bool dirty;
};

static void usage(FILE *out)
{
	fprintf(out,
		"Usage: websdl-launcher [OPTIONS]\n"
		"\n"
		"  --color RRGGBB   background colour (default 1d4e89)\n"
		"  --show-cursor    do not hide the mouse cursor\n"
		"  --version        print the version and exit\n"
		"  --help           print this help and exit\n");
}

static bool parse_color(const char *s, Uint8 *r, Uint8 *g, Uint8 *b)
{
	char *end;
	unsigned long v;

	if (strlen(s) != 6)
		return false;
	v = strtoul(s, &end, 16);
	if (*end != '\0')
		return false;
	*r = (Uint8)(v >> 16);
	*g = (Uint8)(v >> 8);
	*b = (Uint8)v;
	return true;
}

static struct touch_point *find_point(struct launcher *l, SDL_FingerID id, bool allocate)
{
	for (int i = 0; i < MAX_FINGERS; i++)
		if (l->points[i].active && l->points[i].id == id)
			return &l->points[i];
	if (!allocate)
		return NULL;
	for (int i = 0; i < MAX_FINGERS; i++)
		if (!l->points[i].active) {
			l->points[i].id = id;
			l->points[i].active = true;
			return &l->points[i];
		}
	return NULL;
}

static void handle_finger(struct launcher *l, const SDL_TouchFingerEvent *f)
{
	const char *what;
	struct touch_point *p;
	float x = f->x * (float)l->width;
	float y = f->y * (float)l->height;

	switch (f->type) {
	case SDL_EVENT_FINGER_DOWN:
		what = "down";
		p = find_point(l, f->fingerID, true);
		break;
	case SDL_EVENT_FINGER_MOTION:
		what = "move";
		p = find_point(l, f->fingerID, true);
		break;
	default:
		what = f->type == SDL_EVENT_FINGER_UP ? "up" : "cancel";
		p = find_point(l, f->fingerID, false);
		if (p)
			p->active = false;
		l->dirty = true;
		SDL_Log("touch %s finger=%" SDL_PRIu64 " x=%.0f y=%.0f", what,
			(Uint64)f->fingerID, x, y);
		return;
	}

	if (p) {
		p->x = x;
		p->y = y;
		l->dirty = true;
	}
	SDL_Log("touch %s finger=%" SDL_PRIu64 " x=%.0f y=%.0f pressure=%.2f", what,
		(Uint64)f->fingerID, x, y, f->pressure);
}

static void render(struct launcher *l)
{
	SDL_SetRenderDrawColor(l->renderer, l->r, l->g, l->b, SDL_ALPHA_OPAQUE);
	SDL_RenderClear(l->renderer);

	SDL_SetRenderDrawColor(l->renderer, 255, 255, 255, SDL_ALPHA_OPAQUE);
	for (int i = 0; i < MAX_FINGERS; i++) {
		const struct touch_point *p = &l->points[i];
		if (!p->active)
			continue;
		SDL_FRect rect = {
			p->x - MARKER_SIZE / 2, p->y - MARKER_SIZE / 2, MARKER_SIZE, MARKER_SIZE
		};
		SDL_RenderFillRect(l->renderer, &rect);
	}

	SDL_RenderPresent(l->renderer);
	l->dirty = false;
}

static bool setup(struct launcher *l, bool show_cursor)
{
	SDL_DisplayID display;
	const SDL_DisplayMode *mode;

	SDL_SetAppMetadata("WebSDL Launcher", websdl_version(), "tech.ossystems.websdl");
	/* A touch must arrive only as a touch, not also as a synthetic mouse click. */
	SDL_SetHint(SDL_HINT_TOUCH_MOUSE_EVENTS, "0");

	if (!SDL_Init(SDL_INIT_VIDEO)) {
		SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "SDL_Init: %s", SDL_GetError());
		return false;
	}

	display = SDL_GetPrimaryDisplay();
	mode = display ? SDL_GetCurrentDisplayMode(display) : NULL;
	if (!mode) {
		SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "no display mode: %s", SDL_GetError());
		return false;
	}

	l->window = SDL_CreateWindow("WebSDL", mode->w, mode->h, SDL_WINDOW_FULLSCREEN);
	if (!l->window) {
		SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "SDL_CreateWindow: %s", SDL_GetError());
		return false;
	}

	l->renderer = SDL_CreateRenderer(l->window, NULL);
	if (!l->renderer) {
		SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "SDL_CreateRenderer: %s", SDL_GetError());
		return false;
	}
	SDL_GetRenderOutputSize(l->renderer, &l->width, &l->height);

	if (!show_cursor)
		SDL_HideCursor();

	SDL_Log("websdl-launcher %s, SDL %d.%d.%d, video driver %s, renderer %s",
		websdl_version(), SDL_VERSIONNUM_MAJOR(SDL_GetVersion()),
		SDL_VERSIONNUM_MINOR(SDL_GetVersion()), SDL_VERSIONNUM_MICRO(SDL_GetVersion()),
		SDL_GetCurrentVideoDriver(), SDL_GetRendererName(l->renderer));
	SDL_Log("display %s: %dx%d @ %.2f Hz, output %dx%d", SDL_GetDisplayName(display),
		mode->w, mode->h, mode->refresh_rate, l->width, l->height);
	return true;
}

int main(int argc, char **argv)
{
	struct launcher l = { .r = 0x1d, .g = 0x4e, .b = 0x89, .dirty = true };
	bool show_cursor = false;
	bool running = true;
	int ret = EXIT_SUCCESS;

	for (int i = 1; i < argc; i++) {
		if (!strcmp(argv[i], "--color") && i + 1 < argc) {
			if (!parse_color(argv[++i], &l.r, &l.g, &l.b)) {
				fprintf(stderr, "websdl-launcher: bad colour '%s'\n", argv[i]);
				return EXIT_FAILURE;
			}
		} else if (!strcmp(argv[i], "--show-cursor")) {
			show_cursor = true;
		} else if (!strcmp(argv[i], "--version")) {
			printf("websdl-launcher %s\n", websdl_version());
			return EXIT_SUCCESS;
		} else if (!strcmp(argv[i], "--help")) {
			usage(stdout);
			return EXIT_SUCCESS;
		} else {
			usage(stderr);
			return EXIT_FAILURE;
		}
	}

	if (!setup(&l, show_cursor)) {
		ret = EXIT_FAILURE;
		goto out;
	}

	while (running) {
		SDL_Event ev;

		if (l.dirty)
			render(&l);

		if (!SDL_WaitEvent(&ev))
			continue;
		do {
			switch (ev.type) {
			case SDL_EVENT_QUIT:
				running = false;
				break;
			case SDL_EVENT_FINGER_DOWN:
			case SDL_EVENT_FINGER_MOTION:
			case SDL_EVENT_FINGER_UP:
			case SDL_EVENT_FINGER_CANCELED:
				handle_finger(&l, &ev.tfinger);
				break;
			case SDL_EVENT_MOUSE_BUTTON_DOWN:
			case SDL_EVENT_MOUSE_BUTTON_UP:
				SDL_Log("mouse button %u %s x=%.0f y=%.0f", ev.button.button,
					ev.button.down ? "down" : "up", ev.button.x, ev.button.y);
				break;
			case SDL_EVENT_KEY_DOWN:
				SDL_Log("key %s", SDL_GetKeyName(ev.key.key));
				if (ev.key.key == SDLK_ESCAPE)
					running = false;
				break;
			case SDL_EVENT_WINDOW_EXPOSED:
				l.dirty = true;
				break;
			default:
				break;
			}
		} while (SDL_PollEvent(&ev));
	}

out:
	if (l.renderer)
		SDL_DestroyRenderer(l.renderer);
	if (l.window)
		SDL_DestroyWindow(l.window);
	SDL_Quit();
	return ret;
}
