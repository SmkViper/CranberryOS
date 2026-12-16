#ifndef KERNEL_MEMORYMANAGEMENT_BLOCKALLOCATORBASE_H
#define KERNEL_MEMORYMANAGEMENT_BLOCKALLOCATORBASE_H

#include <cstddef>
#include <cstdint>

namespace MemoryManagement
{
    class BlockAllocatorBase
    {
    protected:
        struct BlockHeader;

    public:
        /**
         * Default constructor
         * 
         * @param apInitialFreeBlock The initial block of free memory
         */
        explicit BlockAllocatorBase(BlockHeader* apInitialFreeBlock);

        /**
         * Destructor
         */
        virtual ~BlockAllocatorBase() = default;

        // Disable copying and moving
        BlockAllocatorBase(BlockAllocatorBase&&) = delete;
        BlockAllocatorBase(BlockAllocatorBase const&) = delete;
        BlockAllocatorBase& operator=(BlockAllocatorBase&&) = delete;
        BlockAllocatorBase& operator=(BlockAllocatorBase const&) = delete;

        /**
         * Attempts to allocate a chunk of the given size, with pointer alignment
         * 
         * @param aSize The amount of memory requested. If size is 0, null will be returned
         * @return The allocated memory, or null if allocation failed
         */
        [[nodiscard]] void* Malloc(std::size_t aSize);

        /**
         * Frees the memory pointed at by the given pointer, must be memory allocated by this allocator
         * 
         * @param apPtr The memory to free
         */
        void Free(void* apPtr);

        /**
         * Checks to see if this pointer could possibly have come from this allocator
         * 
         * @param apPtr Pointer to check
         * @return True if it might have come from this allocator, false if it definitely did not
         */
        [[nodiscard]] virtual bool PointerInAllocator(void* apPtr) const = 0;

    protected:
        /**
         * Creates the initial free block representing the whole page
         * 
         * @param apMemoryStart The start of memory that is free
         * @param aMemoryCapacity The size of the free memory
         * @return The free block for the page
         */
        [[nodiscard]] static BlockHeader* CreateInitialFreeBlock(void* apMemoryStart, std::size_t aMemoryCapacity);

        struct ChildMoveConstructorKey {};

        /**
         * Special constructor to support child move construction
         * 
         * @param arOther The base to steal from
         * @param aKey The key authorizing the child to call this function
         */
        BlockAllocatorBase(BlockAllocatorBase& arOther, ChildMoveConstructorKey aKey);

        /**
         * Swap our member data with the other allocator
         * 
         * @param arOther The other allocator to swap with
         */
        void Swap(BlockAllocatorBase& arOther);

        /**
         * Checks to see if all blocks are valid and freed - panics if they aren't
         */
        void ValidateAllBlocksFreed() const;

        struct RequestedMemory
        {
            void* pPtr = nullptr;
            std::size_t ActualSize = 0;
        };

        /**
         * Request more memory from the child class
         * 
         * @param aMinimumSize The minimum amount of memory requested
         * @return The requested memory (if it was able to be obtained)
         */
        virtual RequestedMemory RequestMoreMemory(std::size_t aMinimumSize) = 0;

    private:
        [[nodiscard]] BlockHeader* FindFreeBlock(std::size_t aSize) const;
        [[nodiscard]] BlockHeader* CreateFreeBlock(std::size_t aSize);
        void MergeFreeBlocks();

        BlockHeader* pBlockList = nullptr;
        BlockHeader* pLastBlock = nullptr;
    };
}

#endif // KERNEL_MEMORYMANAGEMENT_BLOCKALLOCATORBASE_H