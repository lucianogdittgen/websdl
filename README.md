# WebSDL

A lightweight web engine for embedded kiosk and HMI displays, written in C on
top of SDL3. It renders a documented *Supported Subset* of HTML, CSS and
JavaScript for Pages written to run on it; it is not a general-purpose browser.

Terminology, decisions and the Yocto integration live in
[meta-websdl](https://github.com/lucianogdittgen/meta-websdl)
(`GLOSSARY.md`, `docs/adr/`).

## Layout

- `include/websdl/`, `src/`: libwebsdl, the Engine.
- `launcher/`: `websdl-launcher`, which shows one Page fullscreen on a device.

## Building

    meson setup build
    meson compile -C build

Options: `-Dlibrary=false` builds only the Launcher against an installed
libwebsdl; `-Dlauncher=false` builds only the library.

## Status

M0: the Launcher fills the screen with a colour and logs touch input, to prove
the KMS/DRM + GLES2 + evdev path on a device. No HTML yet.
