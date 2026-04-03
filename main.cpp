#include <unistd.h>
#include <iostream>
#include "allocator.h"
#include <string.h>

int main()
{
    std::cout << "Program running...." << std::endl;
    Allocator allocator;
    // Point 1 : adresses différentes
    std::string *p = static_cast<std::string *>(allocator.my_malloc(32));
    char *q = static_cast<char *>(allocator.my_malloc(64));
    char *r = static_cast<char *>(allocator.my_malloc(12));
    std::cout << "p: " << static_cast<void *>(p) << std::endl;
    std::cout << "q: " << static_cast<void *>(q) << std::endl;
    std::cout << "r: " << static_cast<void *>(r) << std::endl;

    // Point 2 : écrire puis relire
    *p = "Hello world !";
    std::cout << "Value written in p: " << *p << " at address " << static_cast<void *>(p) << std::endl;

    // Point 3 : réutilisation après free
    allocator.my_free(q);
    char *s = static_cast<char *>(allocator.my_malloc(64));
    std::cout << "q (released): " << static_cast<void *>(q) << std::endl;
    std::cout << "s (new): " << static_cast<void *>(s) << std::endl;

    std::cout << "Can reuse memory that was previously freed" << std::endl;
    std::cout << "Value in p: " << *p << " at address " << static_cast<void *>(p) << std::endl;

    return 0;
}