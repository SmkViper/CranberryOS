#include "../../MemoryManagement/SimpleBufferAllocator.h"

#include <bit>
#include <cstdint>
#include "../Framework.h"

namespace UnitTests::MemoryManagement::SimpleBufferAllocator
{
    namespace
    {
        /**
         * Testing basic malloc/free behavior
         */
        void MallocFreeTests()
        {
            // NOLINTNEXTLINE(cppcoreguidelines-avoid-c-arrays,hicpp-avoid-c-arrays,modernize-avoid-c-arrays,cppcoreguidelines-avoid-magic-numbers,readability-magic-numbers)
            uint8_t buffer[1024] = {};
            auto testAllocator = ::MemoryManagement::SimpleBufferAllocator::Create(buffer);

            auto* const poriginalMemory = testAllocator.Malloc(sizeof(uint32_t));
            EmitTestResult(poriginalMemory != nullptr, "SimpleBufferAllocator::Malloc returns non-null");

            // read/write to ensure we have access to the memory
            constexpr auto testValue = 0xFEFE'ABCDU;
            // using volatile to try to ensure the values are written and read and not cached
            auto volatile* const ptestMemory = std::bit_cast<uint32_t volatile*>(poriginalMemory);
            *ptestMemory = testValue;
            EmitTestResult(*ptestMemory == testValue, "SimpleBufferAllocator::Malloc memory read/write");

            auto* const potherMemory = testAllocator.Malloc(sizeof(uint32_t));
            EmitTestResult(potherMemory != poriginalMemory, "SimpleBufferAllocator::Malloc returns seperate pointer");

            testAllocator.Free(poriginalMemory);

            auto* const preusedMemory = testAllocator.Malloc(sizeof(uint32_t));
            EmitTestResult(preusedMemory == poriginalMemory, "SimpleBufferAllocator::Malloc reused free memory");

            testAllocator.Free(preusedMemory);
            testAllocator.Free(potherMemory);
            // Additional testing is done implicitly via the allocator destructor, which panics if there is any unfreed
            // or corrupted memory blocks
        }
    } // anonymous namespace

    // #TODO: Figure out if there is a better way to fix this
    // Unclear why clang-tidy thinks internal linkage works here, as it's called from Framework.cpp
    // NOLINTNEXTLINE(misc-use-internal-linkage)
    void Run()
    {
        MallocFreeTests();
    }
} // UnitTests::MemoryManagement::SimpleAllocator namespace