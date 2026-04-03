#ifndef METADATA_H
#define METADATA_H

#include <cstddef>

struct Metadata
{
    bool occupied;
    size_t size;
    Metadata *next;
};

#endif