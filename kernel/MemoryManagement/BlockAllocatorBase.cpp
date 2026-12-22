#include "BlockAllocatorBase.h"

#include <bit>
#include <cstddef>
#include <cstdint>
#include <memory>
#include <utility>
#include "../Debug.h"

namespace MemoryManagement
{
    namespace
    {
        constexpr std::uintptr_t FreeMagicCS = 0xFEFE'FEFE'FEFE'FEFEULL;
        constexpr std::uintptr_t AllocatedMagicCS = 0xCDCD'CDCD'CDCD'CDCDULL;

        /**
         * Checks to see if the given magic value is a valid one
         * 
         * @param aPossibleMagic Magic to check
         * @return True if it is one of the valid values
         */
        bool ValidMagic(std::uintptr_t const aPossibleMagic)
        {
            return (aPossibleMagic == FreeMagicCS) || (aPossibleMagic == AllocatedMagicCS);
        }
    }

    struct BlockAllocatorBase::BlockHeader
    {
        /**
         * Splits this block into two, ensuring that the block has the given size, and the new block has whatever is
         * remaining
         * 
         * @param aDesiredSize The amount of memory this block should now use (new block gets whatever is left)
         * @return True if the block was split
         */
        [[nodiscard]] bool SplitIfWorthIt(std::size_t aDesiredSize);

        /**
         * Attempt to merge this block with its next block, if it is free
         * 
         * @return True if a block was merged
         */
        [[nodiscard]] bool AttemptToMerge();

        /**
         * Get the memory the block is pointing at
         * 
         * @return The memory the block points at
         */
        [[nodiscard]] void* GetMemory();

        /**
         * Checks to see if this block is flagged as free
         * 
         * @return True if free
         */
        [[nodiscard]] bool IsFree() const { return Magic == FreeMagicCS; }

        // TODO: Might be worth ensuring that the memory of freed blocks is filled with a marker value to detect
        // memory corruption
        /**
         * Checks to see if this block is valid
         * 
         * @return True if valid
         */
        [[nodiscard]] bool IsValid() const { return ValidMagic(Magic); }

        std::size_t Size = 0;
        BlockHeader* pNextBlock = nullptr;
        std::uintptr_t Magic = FreeMagicCS; // used for both a free/allocated flag, and memory underflow detection
    };

    bool BlockAllocatorBase::BlockHeader::SplitIfWorthIt(std::size_t const aDesiredSize)
    {
        auto blockSplit = false;
        if (Size < aDesiredSize)
        {
            Debug::Panic("Block size not large enough for desired size!");
        }
        if (!IsFree())
        {
            Debug::Panic("Attempted to split a non-free block!");
        }

        // we'll consider a block worth splitting if it results in enough space for another block header and a pointer
        if (Size >= (aDesiredSize + sizeof(BlockHeader) + sizeof(void*)))
        {
            auto* const pnewBlockMemory = std::bit_cast<uint8_t*>(GetMemory()) + aDesiredSize;
            // caller is responsible for freeing, not us, and they're getting a raw pointer, not our block
            auto* const pnewBlock = std::construct_at(
                std::bit_cast<BlockHeader*>(pnewBlockMemory),
                BlockHeader{
                    .Size = Size - aDesiredSize - sizeof(BlockHeader),
                    .pNextBlock = pNextBlock,
                    .Magic = FreeMagicCS
                }
            );

            pNextBlock = pnewBlock;
            Size = aDesiredSize;
            blockSplit = true;
        }
        return blockSplit;
    }

    bool BlockAllocatorBase::BlockHeader::AttemptToMerge()
    {
        auto blockMerged = false;
        if (pNextBlock == nullptr)
        {
            return blockMerged;
        }
        if (!IsFree())
        {
            Debug::Panic("Attempted to merge a non-free block!");
        }

        auto const adjacentBlockPtr = std::bit_cast<uintptr_t>(GetMemory()) + Size;
        if ((adjacentBlockPtr == std::bit_cast<uintptr_t>(pNextBlock)) && pNextBlock->IsFree())
        {
            auto* const poriginalNextBlock = pNextBlock;
            pNextBlock = pNextBlock->pNextBlock;

            Size += sizeof(BlockHeader) + poriginalNextBlock->Size;
            // #TODO: std::destroy when we have it
            poriginalNextBlock->~BlockHeader();

            blockMerged = true;
        }
        return blockMerged;
    }

    void* BlockAllocatorBase::BlockHeader::GetMemory()
    {
        // NOLINTNEXTLINE(cppcoreguidelines-pro-bounds-pointer-arithmetic)
        return std::bit_cast<void*>(this + 1);
    }

    BlockAllocatorBase::BlockAllocatorBase(BlockHeader* const apInitialFreeBlock)
        : pBlockList{ apInitialFreeBlock }
        , pLastBlock{ pBlockList }
    {}

    BlockAllocatorBase::BlockAllocatorBase(BlockAllocatorBase& arOther, ChildMoveConstructorKey /*aKey*/)
        : pBlockList{ arOther.pBlockList }
        , pLastBlock{ arOther.pLastBlock }
    {
        arOther.pBlockList = nullptr;
        arOther.pLastBlock = nullptr;
    }

    void* BlockAllocatorBase::Malloc(size_t const aSize)
    {
        // #TODO: Likely going to want to eventually support custom alignment
        constexpr auto defaultAlignmentC = alignof(void*);
        static_assert((sizeof(BlockHeader) % defaultAlignmentC) == 0,
            "Block header needs to be a multiple of alignment for malloc to guarantee alignment"
        );

        // #TODO: May want to support zero sized allocations returning a single byte
        void* pretVal = nullptr;
        if (aSize > 0)
        {
            // we need to adjust the size so that if we're splitting the block the next block ends up on the right
            // alignment
            auto const sizePlusAlign = aSize + (defaultAlignmentC -(aSize % defaultAlignmentC));
            
            auto* pnewBlock = FindFreeBlock(sizePlusAlign);
            if (pnewBlock == nullptr)
            {
                pnewBlock = CreateFreeBlock(sizePlusAlign);
            }
            if (pnewBlock != nullptr)
            {
                if (pnewBlock->SplitIfWorthIt(sizePlusAlign))
                {
                    // the block was split, so if this used to be our last block, update the last block to point at the
                    // new last
                    if (pnewBlock == pLastBlock)
                    {
                        pLastBlock = pnewBlock->pNextBlock;
                    }
                }

                pnewBlock->Magic = AllocatedMagicCS;
                // #TODO: Might be worth validating the memory here against a known magic to detect corruption
                pretVal = pnewBlock->GetMemory();
            }
        }
        return pretVal;
    }

    void BlockAllocatorBase::Free(void* const apPtr)
    {
        // allow a free of null to succeed immediately
        if (apPtr == nullptr)
        {
            return;
        }

        if (!PointerInAllocator(apPtr))
        {
            Debug::Panic("Tried to free pointer with wrong allocator!");
        }
        // block header is right before the pointer itself
        auto* const pheader = std::bit_cast<BlockHeader*>(apPtr) - 1;
        if (!pheader->IsValid())
        {
            Debug::Panic("Memory corruption in block, OR pointer is not at start of block!");
        }
        if (pheader->IsFree())
        {
            Debug::Panic("Attempted to double-free memory!");
        }

        pheader->Magic = FreeMagicCS;
        MergeFreeBlocks();
    }

    auto BlockAllocatorBase::CreateInitialFreeBlock(void* const apMemoryStart, std::size_t const aMemoryCapacity) -> BlockHeader*
    {
        if (aMemoryCapacity <= sizeof(BlockHeader))
        {
            Debug::Panic("Not enough memory to hold a single block");
        }
        
        // we're placement newing into a page that is owned by our caller, so we don't need to do any explicit
        // ownership here
        return std::construct_at(
            std::bit_cast<BlockHeader*>(apMemoryStart),
            BlockHeader{
                .Size = aMemoryCapacity - sizeof(BlockHeader), 
                .pNextBlock = nullptr,
                .Magic = FreeMagicCS
            }
        );
    }

    void BlockAllocatorBase::Swap(BlockAllocatorBase& arOther)
    {
        // NOTE: This is protected because it's provided so child classes can support swap and move - we don't want
        // just any code calling this, cause it could result in breaking the child allocator
        using std::swap;
        swap(pBlockList, arOther.pBlockList);
        swap(pLastBlock, arOther.pLastBlock);
    }

    void BlockAllocatorBase::ValidateAllBlocksFreed() const
    {
        auto const* pcurBlock = pBlockList;
        while (pcurBlock != nullptr)
        {
            if (!pcurBlock->IsValid())
            {
                Debug::Panic("Corrupted block in list!");
            }
            if (!pcurBlock->IsFree())
            {
                Debug::Panic("Unfreed memory in list!");
            }
            pcurBlock = pcurBlock->pNextBlock;
        }
    }

    /**
     * Finds a free block of the given size or larger
     * 
     * @param aSize Size of block needed
     * @return A block of the given size or larger, or null of none found
     */
    auto BlockAllocatorBase::FindFreeBlock(std::size_t const aSize) const -> BlockHeader*
    {
        auto* pcurBlock = pBlockList;
        auto* pretVal = static_cast<BlockHeader*>(nullptr);
        while ((pcurBlock != nullptr) && (pretVal == nullptr))
        {
            if (!ValidMagic(pcurBlock->Magic))
            {
                Debug::Panic("Invalid magic on memory block - probable memory corruption!");
            }
            if (pcurBlock->IsFree() && (pcurBlock->Size >= aSize))
            {
                pretVal = pcurBlock;
            }
            pcurBlock = pcurBlock->pNextBlock;
        }
        return pretVal;
    }

    /**
     * Attempts to create a new free block of the given size (or larger)
     * 
     * @param aSize Minimum size needed for the new block
     * @return The newly created free block, if it was able to be created
     */
    auto BlockAllocatorBase::CreateFreeBlock(std::size_t const aSize) -> BlockHeader*
    {
        auto* pnewBlock = static_cast<BlockHeader*>(nullptr);
        auto const newMemory = RequestMoreMemory(aSize + sizeof(BlockHeader));
        if (newMemory.pPtr != nullptr)
        {
            // caller is responsible for freeing, not us, and they're getting a raw pointer, not our block
            pnewBlock = std::construct_at(
                std::bit_cast<BlockHeader*>(newMemory.pPtr),
                BlockHeader {
                    .Size = newMemory.ActualSize - sizeof(BlockHeader),
                    .pNextBlock = nullptr,
                    .Magic = FreeMagicCS
                }
            );
            pLastBlock->pNextBlock = pnewBlock;
        }
        return pnewBlock;
    }

    /**
     * Goes through the list of blocks and merges any adjacent free ones
     */
    void BlockAllocatorBase::MergeFreeBlocks()
    {
        auto* pcurBlock = pBlockList;
        while (pcurBlock != nullptr)
        {
            auto* const pnextBlock = pcurBlock->pNextBlock;
            if (pcurBlock->IsFree() && pcurBlock->AttemptToMerge())
            {
                // merged a free block - don't advance pcurBlock since it might be able to be merged again

                // if we merged away the last block, update the last block pointer
                if (pnextBlock == pLastBlock)
                {
                    pLastBlock = pcurBlock;
                }
            }
            else
            {
                // block wasn't free, or didn't merge, so go to next one
                pcurBlock = pnextBlock;
            }
        }
    }
}