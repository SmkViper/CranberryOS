#ifndef KERNEL_MEMORYMANAGEMENT_SIMPLEALLOCATOR_H
#define KERNEL_MEMORYMANAGEMENT_SIMPLEALLOCATOR_H

#include <cstddef>
#include <cstdint>

#include "BlockAllocatorBase.h"

namespace MemoryManagement
{
    class SimpleAllocator final: public BlockAllocatorBase
    {
    public:
        /**
         * Creates a simple allocator wrapping a single page of memory
         * 
         * @param apPage The page of memory to wrap, assumed to be page size
         * @return The created allocator
         */
        static SimpleAllocator Create(void* apPage);

        /**
         * Move constructor
         * 
         * @param amOther Other to move from
         */
        SimpleAllocator(SimpleAllocator&& amOther) noexcept;

        /**
         * Destructor - validates everything is freed and valid
         */
        ~SimpleAllocator() override;

        /**
         * Move assignment operator
         * 
         * @param amOther Other to move from
         * @return This allocator
         */
        SimpleAllocator& operator=(SimpleAllocator&& amOther) noexcept;

        // Disable copying
        SimpleAllocator(SimpleAllocator const&) = delete;
        SimpleAllocator& operator=(SimpleAllocator const&) = delete;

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
        struct PageInfo
        {
            [[nodiscard]] bool ContainsPointer(void* apPtr) const;

            PageInfo* pNextPage = nullptr;
        };

        explicit SimpleAllocator(PageInfo* apPage);

        [[nodiscard]] static PageInfo* CreatePageInfo(void* apPage, PageInfo* apPrevPage);
        [[nodiscard]] static BlockAllocatorBase::BlockHeader* CreateInitialFreeBlock(PageInfo* apEmptyPage);

        PageInfo* pPageListHead = nullptr;
    };
} // MemoryManagement namespace

#endif // KERNEL_MEMORYMANAGEMENT_SIMPLEALLOCATOR_H