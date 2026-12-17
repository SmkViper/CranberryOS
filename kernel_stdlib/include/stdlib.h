// This is a "system" file, so we get to use reserved identifiers
// NOLINTBEGIN(bugprone-reserved-identifier,cert-dcl37-c,cert-dcl51-cpp)
// We are using defines and typedef because this is a C (not C++) header
// NOLINTBEGIN(cppcoreguidelines-macro-usage, cppcoreguidelines-macro-to-enum, modernize-macro-to-enum, modernize-use-using)

#ifndef __KERNEL_STDLIB_STDLIB_H__
#define __KERNEL_STDLIB_STDLIB_H__

#include <stddef.h>

extern "C"
{
    // #TODO: Implement the rest of the header

    /**
     * Allocate the requested amount of memory
     * 
     * @param __aSize The amount of memory to allocate
     * @return The allocated memory, or null on failure
     */
    void* malloc(size_t __aSize);

    /**
     * Frees memory allocated with malloc
     * 
     * @param __apPtr The memory to free
     */
    void free(void* __apPtr);
}

#endif // __KERNEL_STDLIB_STDLIB_H__

// NOLINTEND(cppcoreguidelines-macro-usage, cppcoreguidelines-macro-to-enum, modernize-macro-to-enum, modernize-use-using)
// NOLINTEND(bugprone-reserved-identifier,cert-dcl37-c,cert-dcl51-cpp)