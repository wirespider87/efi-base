#include <Library/UefiLib.h>
#include <Library/BaseLib.h>
#include "util.h"

VOID
mem_copy
(VOID *dest, VOID *src, UINTN size)
{
    UINT8 *d = (UINT8 *)dest;
    UINT8 *s = (UINT8 *)src;
    for (; size > 0; size--, d++, s++) *d = *s;
}

BOOLEAN
check_mask
(unsigned char *base, unsigned char *pattern, unsigned char *mask)
{
    for (; *mask != '\0'; base++, pattern++, mask++) if (*mask == 'x' && *base != *pattern) return FALSE;
    return TRUE;
}

VOID
*find_pattern
(unsigned char *base, UINTN size, unsigned char *pattern, unsigned char *mask)
{
    UINTN mask_l = AsciiStrLen(mask);
    if (size < mask_l) return NULL;

    size -= mask_l;

    for (UINTN i = 0; i <= size; i++)
    {
        VOID *addr = &base[i];
        if (check_mask(addr, pattern, mask)) return addr;
    }

    return NULL;
}
