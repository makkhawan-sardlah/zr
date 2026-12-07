
#include "zero.h"

#include <pthread.h>

int zr_zero_add(zr_zero_t *__restrict__ __zero1,zr_zero_t *__restrict__ __zero2) {
    zr_zero_t *__zero_n1 = __zero1;
    zr_zero_t *__zero_n2 = __zero2;
    for (size_t i = 0; i < 256; i++)
    {
        if (__zero1->__data == __zero2->__data)
        {
            __zero_n1->__freq += __zero_n2->__freq;
            __zero_n1 = __zero_n1->__next_init;
            __zero_n2 = __zero_n2->__next_init;
            continue;
        }
        return 1;
    }
    return 0;
}

int zr_zero_sort(zr_zero_t *__restrict__ __zero) {
    zr_zero_t *__restrict__ __zero_n = __zero->__next;
    zr_zero_t *__restrict__ __zero_b = __zero;
    zr_zero_t *__restrict__ __zero_set = NULL;
    while (1)
    {
        if (__zero_set != NULL)
        {
            if (__zero_set->__freq > __zero_n->__freq)
            {
                __zero_set->__next = __zero_n;
                __zero_b->__next = __zero_set;
                __zero_set = NULL;
            }
        } else {
            if (__zero_b->__freq < __zero_n->__freq)
            {
                __zero_set = __zero_n;
                __zero_b->__next = __zero_n->__next;
                __zero_b = __zero;
                __zero_n = __zero->__next;
                continue;
            }
        }
        if (__zero_n->__next == NULL)
        {
            return 0;
        }
        __zero_b = __zero_n;
        __zero_n = __zero_n->__next;
    }
}

int zr_encoding_zero(zr_zero_t *__restrict__ __zero, const unsigned char *__restrict__ __src, size_t __size) {
    zr_zero_t *__restrict__ __zero_n = __zero;
    for (size_t i = 0; i < __size; i++)
    {
        while (1)
        {
            if (__zero_n->__data == __src[i])
            {
                __zero_n->__freq ++;
                break;
            } else {
                if (__zero_n->__next == NULL)
                {
                    return 1;
                }
                __zero_n = __zero_n->__next;
            }
        }
        __zero_n = __zero;
    }
    return 0;
}

void* __zr_encoding_zero_multi(void *arg) {
    __zr_zero_count_multi_t *__multi = (__zr_zero_count_multi_t*)arg;
    zr_zero_t *__restrict__ __zero_n = __multi->__zero;
    for (size_t i = __multi->__id; i < *__multi->__size; i = i + __multi->__threads)
    {
        for (size_t z = 0; z < 256; z++)
        {
            if (__zero_n->__data == __multi->__src[i])
            {
                __zero_n->__freq ++;
                break;
            } else {
                if (__zero_n->__next == NULL)
                {
                    __multi->__status = 9;
                    return NULL;
                }
                __zero_n = __zero_n->__next;
            }
        }
        __zero_n = __multi->__zero;
    }
    __multi->__status = 1;
    return NULL;
}

int zr_encoding_zero_multi(zr_zero_t *__restrict__ __zero, const unsigned char *__restrict__ __src, size_t __size, const unsigned int __threads) {
    __zr_zero_count_multi_t *__multi[__threads];
    for (size_t i = 0; i < __threads; i++)
    {
        __multi[i] = malloc(sizeof(__zr_zero_count_multi_t));
        __multi[i]->__id = i;
        __multi[i]->__size = &__size;
        __multi[i]->__src = __src;
        __multi[i]->__status = 0;
        __multi[i]->__threads = __threads;
        zr_malloc_zero(&__multi[i]->__zero);
        pthread_create(&__multi[i]->__pthread,NULL,__zr_encoding_zero_multi,__multi[i]);
    }
    for (size_t i = 0; i < __threads; i++)
    {
        pthread_join(__multi[i]->__pthread,NULL);
    }
    for (size_t i = 0; i < __threads; i++)
    {
        zr_zero_add(__zero,__multi[i]->__zero);
        free(__multi[i]);
    }
    return 0;
}
