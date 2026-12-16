/* SPDX-License-Identifier: MIT */
#ifndef WEBSDL_WEBSDL_H
#define WEBSDL_WEBSDL_H

#ifdef __cplusplus
extern "C" {
#endif

#if defined(__GNUC__)
#define WEBSDL_API __attribute__((visibility("default")))
#else
#define WEBSDL_API
#endif

/* Version of the libwebsdl the caller was compiled against. */
#define WEBSDL_VERSION_MAJOR 0
#define WEBSDL_VERSION_MINOR 0
#define WEBSDL_VERSION_PATCH 1

/* Version of the libwebsdl loaded at run time, as "MAJOR.MINOR.PATCH". */
WEBSDL_API const char *websdl_version(void);

#ifdef __cplusplus
}
#endif

#endif /* WEBSDL_WEBSDL_H */
