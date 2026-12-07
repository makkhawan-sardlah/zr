
#include "core.h"

typedef struct __zr_zero_count_multi_t
{
    pthread_t __pthread;
    int8_t __status;
    unsigned int __threads;
    unsigned int __id;
    size_t *__size;
    const unsigned char *__src;
    zr_zero_t *__restrict__ __zero;
    zr_zero_t *__restrict__ __init;
}__zr_zero_count_multi_t;
