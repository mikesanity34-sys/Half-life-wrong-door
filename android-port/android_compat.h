#pragma once
#include <ctype.h>
#include <stdio.h>
#include <stddef.h>
#include <strings.h>

#ifndef CALLBACK
#define CALLBACK
#endif
#ifndef __cdecl
#define __cdecl
#endif
#ifndef _cdecl
#define _cdecl
#endif
#ifndef stricmp
#define stricmp strcasecmp
#endif

#ifndef _snprintf
#define _snprintf snprintf
#endif

static inline char *wdoor_strupr(char *value)
{
    if (!value)
        return value;
    for (char *p = value; *p; ++p)
        *p = (char)toupper((unsigned char)*p);
    return value;
}

#ifndef strupr
#define strupr wdoor_strupr
#endif
