#include <cstddef>
#include <string.h>

// Pulled from MemoryManager.h
// We aren't including it directly to avoid a circular reference between the kernel and the standard library
// #TODO: Is there a better way to do this dependency?
namespace MemoryManager
{
    void* KernelMalloc(std::size_t aSize);
    void KernelFree(void* apPtr);
}

extern "C"
{
    void* malloc(size_t const __aSize)
    {
        return MemoryManager::KernelMalloc(__aSize);
    }

    void free(void* const __apPtr)
    {
        MemoryManager::KernelFree(__apPtr);
    }
}