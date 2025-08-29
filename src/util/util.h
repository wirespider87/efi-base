#pragma once

#include <Uefi.h>

#define stm(s) ((s) * 1000000)

VOID mem_copy(VOID *dest, VOID *src, UINTN size);
BOOLEAN check_mask(unsigned char *base, unsigned char *pattern, unsigned char *mask);
VOID *find_pattern(unsigned char *base, UINTN size, unsigned char *pattern, unsigned char *mask);
