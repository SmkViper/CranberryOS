#ifndef KERNEL_MEMORYMANAGEMENT_SIMPLEBUFFERALLOCATOR_H
#define KERNEL_MEMORYMANAGEMENT_SIMPLEBUFFERALLOCATOR_H

#include <cstddef>
#include <cstdint>

#include "BlockAllocatorBase.h"

namespace MemoryManagement
{
    class SimpleBufferAllocator final: public BlockAllocatorBase
    {
    public:
        /**
         * Creates a simple allocator wrapping a statically allocated buffer
         * 
         * @param aBuffer The buffer to use as memory
         * @return The created allocator
         */
        template<std::size_t aSize>
        static SimpleBufferAllocator Create(uint8_t (&aBuffer)[aSize]) // NOLINT(cppcoreguidelines-avoid-c-arrays,hicpp-avoid-c-arrays,modernize-avoid-c-arrays)
        {
            return SimpleBufferAllocator{ static_cast<uint8_t*>(aBuffer), aSize };
        }

        /**
         * Move constructor
         * 
         * @param amOther Other to move from
         */
        SimpleBufferAllocator(SimpleBufferAllocator&& amOther) noexcept;

        /**
         * Destructor - validates everything is freed and valid
         */
        ~SimpleBufferAllocator() override;

        /**
         * Move assignment operator
         * 
         * @param amOther Other to move from
         * @return This allocator
         */
        SimpleBufferAllocator& operator=(SimpleBufferAllocator&& amOther) noexcept;

        // Disable copying
        SimpleBufferAllocator(SimpleBufferAllocator const&) = delete;
        SimpleBufferAllocator& operator=(SimpleBufferAllocator const&) = delete;

        /**
         * Checks to see if this pointer could possibly have come from this allocator
         * 
         * @param apPtr Pointer to check
         * @return True if it might have come from this allocator, false if it definitely did not
         */
        [[nodiscard]] bool PointerInAllocator(void* apPtr) const override;

    protected:
        /**
         * Request more memory from the child class
         * 
         * @param aMinimumSize The minimum amount of memory requested
         * @return The requested memory (if it was able to be obtained)
         */
        RequestedMemory RequestMoreMemory(std::size_t aMinimumSize) override;

    private:
        SimpleBufferAllocator(uint8_t* apBuffer, std::size_t aSize);

        uint8_t* pBuffer = nullptr;
        std::size_t BufferSize = 0;
    };
} // MemoryManagement namespace

#endif // KERNEL_MEMORYMANAGEMENT_SIMPLEBUFFERALLOCATOR_H