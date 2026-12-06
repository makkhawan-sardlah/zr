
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
        __zero_n->__next = malloc(sizeof(zr_zero_t));
        __zero_n = __zero_n->__next;
    }
    __zero_n->__next = NULL;
    *__zero = __zero_init;
    return 0;
}

int zr_zero_add(zr_zero_t *__zero1,zr_zero_t *__zero2) {
    zr_zero_t *__zero_n1 = __zero1;
    zr_zero_t *__zero_n2 = __zero2;
    for (size_t i = 0; i < 256; i++)
    {
        if (__zero1->__data == __zero2->__data)
        {
            __zero_n1->__freq += __zero_n2->__freq;
            __zero_n1 = __zero_n1->__next;
            __zero_n2 = __zero_n2->__next;
            continue;
        }
        return 1;
    }
    return 0;
}

int zr_free_zero(zr_zero_t *__restrict__ __zero) {
    zr_zero_t *__restrict__ __zero_n = __zero;
    while (1)
    {
        if (__zero_n->__next == NULL)
        {
            free(__zero_n);
            break;
        }
        else if (__zero_n->__next->__next == NULL)
        {
            free(__zero_n->__next);
            __zero_n->__next = NULL;
            __zero_n = __zero;
        } else {
            __zero_n = __zero_n->__next;
        }
    }
    return 0;
}

int zr_malloc_zero_count(zr_zero_count_t **__restrict__ __zero_count) {
    *__zero_count = malloc(sizeof(zr_zero_count_t));
    zr_zero_count_t *__zero_count_n = *__zero_count;
    zr_malloc_zero(&__zero_count_n->__init);
    __zero_count_n->__zero = __zero_count_n->__init;
}

int zr_free_zero_count(zr_zero_count_t *__restrict__ __zero_count) {
    zr_free_zero(__zero_count->__init);
    free(__zero_count);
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


