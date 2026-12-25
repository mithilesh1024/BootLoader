#ifndef __STRING_H
#define __STRING_H

#include <stddef.h>

extern size_t strlen(const char *s);
extern int stoi(const char *s);
extern void* memcpy(void* __restrict, const void* __restrict, size_t);

#endif