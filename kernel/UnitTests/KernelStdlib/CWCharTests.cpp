#include <cstdint>
// For some reason clang-tidy doesn't understand that the macros come from this header, so silence it
#include <cwchar> // NOLINT(misc-include-cleaner)

namespace UnitTests::KernelStdlib::CWChar
{
    namespace
    {
        // NOLINTBEGIN(cppcoreguidelines-avoid-magic-numbers,readability-magic-numbers)
        
        static_assert(WCHAR_MIN == 0U, "Unexpected wchar minimum"); // NOLINT(misc-include-cleaner)
        static_assert(WCHAR_MAX == UINT32_MAX, "Unexpected wchar maximum"); // NOLINT(misc-include-cleaner)

        // NOLINTEND(cppcoreguidelines-avoid-magic-numbers,readability-magic-numbers)
    }
}