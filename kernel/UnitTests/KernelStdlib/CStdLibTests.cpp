#include "CStdLibTests.h"

#include <bit>
#include <cstdint>
#include <cstdlib>

#include "../Framework.h"

namespace UnitTests::KernelStdlib::CStdLib
{
    namespace
    {
        /**
         * Testing basic malloc/free behavior
         */
        void MallocFreeTests()
        {
            // the entire point of this test is memory management, so silence the linter here
            // NOLINTBEGIN(cppcoreguidelines-owning-memory,cppcoreguidelines-no-malloc,hicpp-no-malloc)

            // NOTE: Compiler gets a bit too smart and removes malloc and free calls if there are no memory reads and
            // writes between them, which results in test failures. So each malloc/free pair includes a read/write test

            auto* const poriginalMemory = malloc(sizeof(uint32_t));
            EmitTestResult(poriginalMemory != nullptr, "malloc returns non-null");

            // read/write to ensure we have access to the memory
            constexpr auto testValue = 0xFEFE'ABCDU;
            // using volatile to try to ensure the values are written and read and not cached
            auto volatile* ptestMemory = std::bit_cast<uint32_t volatile*>(poriginalMemory);
            *ptestMemory = testValue;
            EmitTestResult(*ptestMemory == testValue, "malloc memory read/write");

            auto* const potherMemory = malloc(sizeof(uint32_t));
            EmitTestResult(potherMemory != poriginalMemory, "malloc returns seperate pointer");
            ptestMemory = std::bit_cast<uint32_t volatile*>(potherMemory);
            *ptestMemory = testValue + 1;
            EmitTestResult(*ptestMemory == testValue + 1, "malloc secondary memory read/write");

            free(poriginalMemory);

            auto* const preusedMemory = malloc(sizeof(uint32_t));
            EmitTestResult(preusedMemory == poriginalMemory, "malloc reused free memory");
            ptestMemory = std::bit_cast<uint32_t volatile*>(preusedMemory);
            *ptestMemory = testValue + 2;
            EmitTestResult(*ptestMemory == testValue + 2, "malloc reused read/write");

            free(preusedMemory);
            free(potherMemory);

            // NOLINTEND(cppcoreguidelines-owning-memory,cppcoreguidelines-no-malloc,hicpp-no-malloc)
        }
    }

    void Run()
    {
        MallocFreeTests();
    }
}