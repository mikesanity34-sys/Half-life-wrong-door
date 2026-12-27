#pragma once
#include <ctype.h>
#include <stdio.h>
#include <stddef.h>
#include "VGUI_KeyCode.h"
#include "VGUI_MouseCode.h"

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
