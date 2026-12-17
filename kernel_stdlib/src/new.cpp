#include <new>

#include <cstdlib>

void* operator new(std::size_t const __aSize)
{
    // #TODO: Handle size of 0 to ensure we always return a pointer (malloc is allowed to return null)
    // #TODO: Throw bad_alloc if malloc returns failure
    return std::malloc(__aSize);
}

void* operator new[](std::size_t const __aSize)
{
    // #TODO: Handle size of 0 to ensure we always return a pointer (malloc is allowed to return null)
    // #TODO: Throw bad_alloc if malloc returns failure
    return std::malloc(__aSize);
}

void operator delete(void* const __apBlock) noexcept
{
    std::free(__apBlock);
}

void operator delete[](void* const __apBlock) noexcept
{
    std::free(__apBlock);
}

void operator delete(void* const __apBlock, std::size_t const /*__aSize*/) noexcept
{
    std::free(__apBlock);
}

void operator delete[](void* const __apBlock, std::size_t const /*__aSize*/) noexcept
{
    std::free(__apBlock);
}