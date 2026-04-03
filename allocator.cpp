#include "allocator.h"
#include <unistd.h>

// For my own implementation of malloc
// 1. Get user's memory size allocation (ex: 32 bytes)
// 2. Get size of metadata struct that will be added with user's memory size allocation
// 3. Check in heap if there is block already free that fit the size of user's request
// 4. Otherwise, get free memory from sbrk and cast it with metadata struct
// 5. Finally, return void* pointer where user can store data

void *Allocator::my_malloc(size_t size)
{
    Metadata *current = head;
    while (current != nullptr)
    {
        if (!current->occupied && current->size >= size)
        {
            current->occupied = true;
            // Return the pointer to the user data, which is just after the metadata in memory.
            // Since the metadata is stored just before the user data, we can return the pointer
            // to the user data by adding 1 to the metadata pointer (which moves it past the
            // metadata struct).
            return current + 1;
        }
        else
        {
            current = current->next;
        }
    }

    // No suitable block found, request more memory from sbrk
    // sbrk returns a pointer to the start of the new memory block, which we can cast to
    // Metadata to store the metadata information
    void *ptr = sbrk(size + sizeof(Metadata));
    Metadata *metadata = reinterpret_cast<Metadata *>(ptr);
    metadata->occupied = true;
    metadata->size = size;
    metadata->next = nullptr;

    if (head == nullptr)
    {
        head = metadata;
    }
    else
    {
        Metadata *current = head;
        while (current->next != nullptr)
        {
            current = current->next;
        }
        current->next = metadata;
    }

    return metadata + 1;
}

void Allocator::my_free(void *ptr)
{
    // Move back the pointer to get the metadata.
    // Since the metadata is stored just before the user data, we can get it by
    // subtracting the size of Metadata from the user pointer
    Metadata *usrPtr = reinterpret_cast<Metadata *>(ptr);
    Metadata *metadata = usrPtr - 1;
    metadata->occupied = false;
}
