#include "SimpleBufferAllocator.h"

#include <cstddef>
#include <cstdint>
#include <utility>
#include "BlockAllocatorBase.h"

namespace MemoryManagement
{
    SimpleBufferAllocator::SimpleBufferAllocator(uint8_t* const apBuffer, std::size_t const aSize)
        : BlockAllocatorBase{ CreateInitialFreeBlock(apBuffer, aSize) }
        , pBuffer{ apBuffer }
        , BufferSize{ aSize }
    {}

    SimpleBufferAllocator::SimpleBufferAllocator(SimpleBufferAllocator&& amOther) noexcept
        : BlockAllocatorBase{ amOther, ChildMoveConstructorKey{} }
        , pBuffer{ amOther.pBuffer }
        , BufferSize{ amOther.BufferSize }
    {
        amOther.pBuffer = nullptr;
        amOther.BufferSize = 0;
    }

    SimpleBufferAllocator::~SimpleBufferAllocator()
    {
        ValidateAllBlocksFreed();
    }

    SimpleBufferAllocator& SimpleBufferAllocator::operator=(SimpleBufferAllocator&& amOther) noexcept
    {
        BlockAllocatorBase::Swap(amOther);

        using std::swap;
        swap(pBuffer, amOther.pBuffer);
        swap(BufferSize, amOther.BufferSize);

        return *this;
    }

    bool SimpleBufferAllocator::PointerInAllocator(void* const apPtr) const
    {
        // Simple sanity check to see if the pointer could theoretically have come from this allocator
        // #TODO: Technically these comparisons are UB, need to replace with std::less once we have it
        // NOLINTNEXTLINE(cppcoreguidelines-pro-bounds-pointer-arithmetic)
        return (apPtr >= pBuffer) && (apPtr < (pBuffer + BufferSize));
    }

    auto SimpleBufferAllocator::RequestMoreMemory(std::size_t const /*aMinimumSize*/) -> RequestedMemory
    {
        // This allocator doesn't support requesting more memory, since it wraps a static chunk
        return RequestedMemory{
            .pPtr = nullptr,
            .ActualSize = 0
        };
    }
} // MemoryManagement namespace