
#include "core.h"

#include <stdio.h>

int zr_malloc(zr_init_t *__restrict__ __zr,size_t *__restrict__ __size) {
    
}

int zr_malloc_zero(zr_zero_t **__restrict__ __zero) {
    zr_zero_t *__restrict__ __zero_init = malloc(sizeof(zr_zero_t));;
    zr_zero_t *__restrict__ __zero_n = __zero_init;
    for (size_t i = 0; i < 256; i++)
    {
        __zero_n->__data = i;
        __zero_n->__freq = 0;
        __zero_n->__next_init = malloc(sizeof(zr_zero_t));
        __zero_n->__next = __zero_n->__next_init;
        __zero_n = __zero_n->__next;
    }
    __zero_n->__next = NULL;
    *__zero = __zero_init;
    return 0;
}

int zr_free_zero(zr_zero_t *__restrict__ __zero) {
    zr_zero_t *__restrict__ __zero_n = __zero;
    while (1)
    {
        if (__zero_n->__next_init == NULL)
        {
            free(__zero_n);
            break;
        }
        else if (__zero_n->__next_init->__next_init == NULL)
        {
            free(__zero_n->__next_init);
            __zero_n->__next_init = NULL;
            __zero_n = __zero;
        } else {
            __zero_n = __zero_n->__next_init;
        }
    }
    return 0;
}

int zr_printf_zero(zr_zero_t *__restrict__ __zero) {
    zr_zero_t *__zero_n = __zero;
    unsigned long long __all = 0;
    for (size_t i = 0; i < 256; i++)
    {
        printf("========== index: %lu ==========\ndata: %c\nfreq: %lu\n",i,__zero_n->__data,__zero_n->__freq);
        __all += __zero_n->__freq;
        __zero_n = __zero_n->__next;
    }
    printf("%llu\n",__all);
}


