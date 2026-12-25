#include "string.h"

size_t strlen(const char *s) {
    if(s == NULL) return 0;
    int index = 0;
    while(s[index++] != '\0');

    return index;
}

int stoi(const char *s) {
    if(s == NULL) return 0;
    int val = 0, index=0;
    while(s[index] != '\0') {
        int temp = s[index] - '0';
        val = (val * 10) + temp;
        index++;
    }
    return val;
}

void* memcpy(void* restrict dstptr, const void* restrict srcptr, size_t size) {
	unsigned char* dst = (unsigned char*) dstptr;
	const unsigned char* src = (const unsigned char*) srcptr;
	for (size_t i = 0; i < size; i++)
		dst[i] = src[i];
	return dstptr;
}
