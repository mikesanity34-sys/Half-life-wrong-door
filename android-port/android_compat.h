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

#ifndef _WIN32
typedef struct { long x; long y; } POINT;
static inline int GetCursorPos(POINT *p) { if (p) { p->x = 0; p->y = 0; } return 0; }
static inline int SetCursorPos(int x, int y) { (void)x; (void)y; return 0; }
#endif
