#include "SimpleAllocator.h"

#include <bit>
#include <cstddef>
#include <cstdint>
// Technically needed for placement new, but for some reason clang-tidy doesn't pick up on that
#include <new> // NOLINT(misc-include-cleaner)
#include <utility>
#include "../Debug.h"
#include "../MemoryManager.h"
#include "BlockAllocatorBase.h"

namespace MemoryManagement
{
    SimpleAllocator SimpleAllocator::Create(void* const apPage)
    {
        return SimpleAllocator{ CreatePageInfo(apPage, nullptr /* no previous page */) };
    }

    SimpleAllocator::SimpleAllocator(PageInfo* const apPage)
        : BlockAllocatorBase{ CreateInitialFreeBlock(apPage) }
        , pPageListHead{ apPage }
    {
        // #TODO: Should we own the page and be responsible for freeing it? Probably. In which case update comments
        // around other NOLINT in this file. Alternatively, maybe a wrapping class that owns the page could be written
        // so we have options for owning and non-owning allocators.
    }

    SimpleAllocator::SimpleAllocator(SimpleAllocator&& amOther) noexcept
        : BlockAllocatorBase{ amOther, ChildMoveConstructorKey{} }
        , pPageListHead{ amOther.pPageListHead }
    {
        amOther.pPageListHead = nullptr;
    }

    SimpleAllocator::~SimpleAllocator()
    {
        // handle null page list head in case we're moved-from
        if (pPageListHead != nullptr)
        {
            // #TODO: Logic here will need to change when we support multiple pages
            if (pPageListHead->pNextPage != nullptr)
            {
                Debug::Panic("Not expecting to support multiple pages yet!");
            }

            ValidateAllBlocksFreed();
        }
    }

    SimpleAllocator& SimpleAllocator::operator=(SimpleAllocator&& amOther) noexcept
    {
        BlockAllocatorBase::Swap(amOther);

        using std::swap;
        swap(pPageListHead, amOther.pPageListHead);

        return *this;
    }

    bool SimpleAllocator::PointerInAllocator(void* const apPtr) const
    {
        // Simple sanity check to see if the pointer could theoretically have come from this allocator
        auto const* pcurPage = pPageListHead;
        auto containsPointer = false;
        while (!containsPointer && (pcurPage != nullptr))
        {
            containsPointer = pcurPage->ContainsPointer(apPtr);
            pcurPage = pcurPage->pNextPage;
        }
        return containsPointer;
    }

    auto SimpleAllocator::RequestMoreMemory(std::size_t const /*aMinimumSize*/) -> RequestedMemory
    {
        // #TODO: Support requesting another page from the memory manager
        return RequestedMemory{
            .pPtr = nullptr,
            .ActualSize = 0
        };
    }

    /**
     * Check to see if the pointer is inside this page
     * 
     * @param apPtr Pointer to check
     * @return True if in this page somewhere
     */
    bool SimpleAllocator::PageInfo::ContainsPointer(void* const apPtr) const
    {
        // NOLINTNEXTLINE(cppcoreguidelines-pro-bounds-pointer-arithmetic)
        auto const pageStart = std::bit_cast<uintptr_t>(this);
        auto const pageEnd = pageStart + MemoryManager::PageSize;
        auto const ptrInteger = std::bit_cast<uintptr_t>(apPtr);
        return (ptrInteger >= pageStart) && (ptrInteger < pageEnd);
    }

    /**
     * Creates a page info for the given page
     * 
     * @param apPage Memory page to make the info for
     * @param apPrevPage The previous page to this new one
     * @return The page info for the empty page
     */
    auto SimpleAllocator::CreatePageInfo(void* const apPage, PageInfo* const apPrevPage) -> PageInfo*
    {
        // We're testing here instead of requiring a reference since we're called from the constructor which takes a
        // page pointer
        // #TODO: Maybe pass page by reference to constructor?
        if (apPage == nullptr)
        {
            Debug::Panic("Cannot create a page info for a null page!");
        }

        auto* const pnextPage = (apPrevPage != nullptr) ? apPrevPage->pNextPage : nullptr;
        // we're placement newing into a page that is owned by our caller, so we don't need to do any explicit
        // ownership here
        auto* const pnewPage = new (apPage) PageInfo{ // NOLINT(cppcoreguidelines-owning-memory)
            .pNextPage = pnextPage
        };
        if (apPrevPage != nullptr)
        {
            apPrevPage->pNextPage = pnewPage;
        }
        return pnewPage;
    }

    /**
     * Creates the initial free block representing the whole page
     * 
     * @param apEmptyPage The page that is free
     * @return The free block for the page
     */
    auto SimpleAllocator::CreateInitialFreeBlock(PageInfo* const apEmptyPage) -> BlockHeader*
    {
        // The empty page we're given is assumed to be page sized, have nothing in it, and its memory to be stored
        // the page info struct itself
        // NOLINTNEXTLINE(cppcoreguidelines-pro-bounds-pointer-arithmetic)
        auto* const ppageMemoryStart = std::bit_cast<void*>(apEmptyPage + 1);
        return BlockAllocatorBase::CreateInitialFreeBlock(ppageMemoryStart, MemoryManager::PageSize - sizeof(PageInfo));
    }
} // MemoryManagement namespace