#ifndef ALLOCATOR_H
#define ALLOCATOR_H

#include "metadata.h"

class Allocator
{
private:
    Metadata *head = nullptr;

public:
    void *my_malloc(size_t size);
    void my_free(void *ptr);
};

#endif