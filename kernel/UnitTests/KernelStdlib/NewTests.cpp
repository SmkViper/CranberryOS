#include "NewTests.h"

#include <bit>
#include <cstdint>

#include "../Framework.h"

namespace UnitTests::KernelStdlib::New
{
    namespace
    {
        /**
         * Testing basic new/delete behavior
         */
        void NewDelete()
        {
            // the entire point of this test is memory management, so silence the linter here
            // NOLINTBEGIN(cppcoreguidelines-owning-memory,cppcoreguidelines-no-malloc,hicpp-no-malloc)

            // NOTE: Compiler gets a bit too smart and removes new and delete calls if there are no memory reads and
            // writes between them, which results in test failures. So each new/delete pair includes a read/write test

            auto* const poriginalMemory = new uint32_t{};
            EmitTestResult(poriginalMemory != nullptr, "new returns non-null");

            // read/write to ensure we have access to the memory
            constexpr auto testValue = 0xFEFE'ABCDU;
            // using volatile to try to ensure the values are written and read and not cached
            auto volatile* ptestMemory = std::bit_cast<uint32_t volatile*>(poriginalMemory);
            *ptestMemory = testValue;
            EmitTestResult(*ptestMemory == testValue, "new memory read/write");

            auto* const potherMemory = new uint32_t{};
            EmitTestResult(potherMemory != poriginalMemory, "new returns seperate pointer");
            ptestMemory = std::bit_cast<uint32_t volatile*>(potherMemory);
            *ptestMemory = testValue + 1;
            EmitTestResult(*ptestMemory == testValue + 1, "new secondary memory read/write");

            delete poriginalMemory;

            auto* const preusedMemory = new uint32_t{};
            EmitTestResult(preusedMemory == poriginalMemory, "new reused free memory");
            ptestMemory = std::bit_cast<uint32_t volatile*>(preusedMemory);
            *ptestMemory = testValue + 2;
            EmitTestResult(*ptestMemory == testValue + 2, "new reused read/write");

            delete preusedMemory;
            delete potherMemory;

            // NOLINTEND(cppcoreguidelines-owning-memory,cppcoreguidelines-no-malloc,hicpp-no-malloc)
        }

        /**
         * Testing array new/delete behavior
         */
        void ArrayNewDelete()
        {
            // the entire point of this test is memory management, so silence the linter here
            // NOLINTBEGIN(cppcoreguidelines-owning-memory,cppcoreguidelines-no-malloc,hicpp-no-malloc)

            constexpr auto arraySizeC = 5U;
            auto* parray = new uint32_t[arraySizeC];
            EmitTestResult(parray != nullptr, "array new returns non-null");

            for (auto curElement = 0U; curElement < arraySizeC; ++curElement)
            {
                parray[curElement] = curElement; // NOLINT(cppcoreguidelines-pro-bounds-pointer-arithmetic)
            }
            auto invalidEntries = 0U;
            for (auto curElement = 0U; curElement < arraySizeC; ++curElement)
            {
                if (parray[curElement] != curElement) // NOLINT(cppcoreguidelines-pro-bounds-pointer-arithmetic)
                {
                    ++invalidEntries;
                }
            }
            EmitTestResult(invalidEntries == 0, "array new read/write");

            delete [] parray;

            // NOLINTEND(cppcoreguidelines-owning-memory,cppcoreguidelines-no-malloc,hicpp-no-malloc)
        }
    }

    void Run()
    {
        NewDelete();
        ArrayNewDelete();
    }
}