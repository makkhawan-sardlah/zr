
#include "core.h"

#include <pthread.h>

int zr_encoding_zero_count(zr_zero_t *__restrict__ __zero, const unsigned char *__restrict__ __src, size_t __size) {
    zr_zero_t *__restrict__ __zero_n = __zero;
    for (size_t i = 0; i < __size; i++)
    {
        for (size_t z = 0; z < 256; z++)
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

typedef struct __zero_count_multi_t
{
    pthread_t __thread_type;
    int8_t __status;
    unsigned int __threads;
    unsigned int __id;
    size_t *__size;
    unsigned char *__src;
    zr_zero_t *__restrict__ __zero;
}__zero_count_multi_t;

void* __zr_encoding_zero_count_multi(void *arg) {
    __zero_count_multi_t *__multi = (__zero_count_multi_t*)arg;
    zr_zero_t *__restrict__ __zero_n = __multi->__zero;
    for (size_t i = 0; i < __multi->__size; i + __multi->__id)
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

int zr_encoding_zero_count_multi(zr_zero_t *__restrict__ __zero, const unsigned char *__restrict__ __src, size_t __size, const unsigned int __threads) {
    __zero_count_multi_t *__multi[__threads];
    for (size_t i = 0; i < __threads; i++)
    {
        __multi[i] = malloc(sizeof(__zero_count_multi_t));
        __multi[i]->__id = i;
        __multi[i]->__size = __size;
        __multi[i]->__src = __src;
        __multi[i]->__status = 0;
        __multi[i]->__threads = __threads;
        zr_malloc_zero(&__multi[i]->__zero);
        pthread_create(__multi[i]->__thread_type,NULL,__zr_encoding_zero_count_multi,__multi[i]);
    }
}
