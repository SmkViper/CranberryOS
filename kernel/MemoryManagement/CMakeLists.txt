target_sources(kernel8.elf
    PRIVATE
        BlockAllocatorBase.h BlockAllocatorBase.cpp
        SimpleAllocator.h SimpleAllocator.cpp
        SimpleBufferAllocator.h SimpleBufferAllocator.cpp
)
