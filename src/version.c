/* SPDX-License-Identifier: MIT */
#include "websdl/websdl.h"

#define WEBSDL_STR2(x) #x
#define WEBSDL_STR(x) WEBSDL_STR2(x)

const char *websdl_version(void)
{
	return WEBSDL_STR(WEBSDL_VERSION_MAJOR) "." WEBSDL_STR(WEBSDL_VERSION_MINOR) "."
		WEBSDL_STR(WEBSDL_VERSION_PATCH);
}
