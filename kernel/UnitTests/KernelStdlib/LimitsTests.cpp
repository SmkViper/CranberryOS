#include <cfloat>
#include <climits>
#include <cstdint>
// For some reason clang-tidy doesn't understand that the macros come from this header, so silence it
#include <cwchar> // NOLINT(misc-include-cleaner)
#include <limits>

namespace UnitTests::KernelStdlib::Limits
{
    namespace
    {
        struct Foo
        {
            constexpr bool operator==(Foo const& aOther) const noexcept { return Data == aOther.Data; };
            int Data = 0;
        };

        static_assert(!std::numeric_limits<Foo>::is_specialized, "Unexpected is_specialized for Foo");
        static_assert(std::numeric_limits<Foo>::min() == Foo{}, "Unexpected min for Foo");
        static_assert(std::numeric_limits<Foo>::max() == Foo{}, "Unexpected max for Foo");

        static_assert(std::numeric_limits<bool>::is_specialized, "Unexpected is_specialized for bool");
        static_assert(std::numeric_limits<bool>::min() == false, "Unexpected min for bool"); // NOLINT(readability-simplify-boolean-expr)
        static_assert(std::numeric_limits<bool>::max() == true, "Unexpected max for bool"); // NOLINT(readability-simplify-boolean-expr)

        static_assert(std::numeric_limits<char>::is_specialized, "Unexpected is_specialized for char");
        static_assert(std::numeric_limits<char>::min() == CHAR_MIN, "Unexpected min for char");
        static_assert(std::numeric_limits<char>::max() == CHAR_MAX, "Unexpected max for char");

        static_assert(std::numeric_limits<signed char>::is_specialized, "Unexpected is_specialized for signed char");
        static_assert(std::numeric_limits<signed char>::min() == SCHAR_MIN, "Unexpected min for signed char");
        static_assert(std::numeric_limits<signed char>::max() == SCHAR_MAX, "Unexpected max for signed char");

        static_assert(std::numeric_limits<unsigned char>::is_specialized, "Unexpected is_specialized for unsigned char");
        static_assert(std::numeric_limits<unsigned char>::min() == 0U, "Unexpected min for unsigned char");
        static_assert(std::numeric_limits<unsigned char>::max() == UCHAR_MAX, "Unexpected max for unsigned char");

        static_assert(std::numeric_limits<wchar_t>::is_specialized, "Unexpected is_specialized for wchar_t");
        static_assert(std::numeric_limits<wchar_t>::min() == WCHAR_MIN, "Unexpected min for wchar_t"); // NOLINT(misc-include-cleaner)
        static_assert(std::numeric_limits<wchar_t>::max() == WCHAR_MAX, "Unexpected max for wchar_t"); // NOLINT(misc-include-cleaner)

        static_assert(std::numeric_limits<char8_t>::is_specialized, "Unexpected is_specialized for char8_t");
        static_assert(std::numeric_limits<char8_t>::min() == 0, "Unexpected min for char8_t");
        static_assert(std::numeric_limits<char8_t>::max() == UCHAR_MAX, "Unexpected max for char8_t");

        static_assert(std::numeric_limits<char16_t>::is_specialized, "Unexpected is_specialized for char16_t");
        static_assert(std::numeric_limits<char16_t>::min() == 0, "Unexpected min for char16_t");
        static_assert(std::numeric_limits<char16_t>::max() == UINT_LEAST16_MAX, "Unexpected max for char16_t");

        static_assert(std::numeric_limits<char32_t>::is_specialized, "Unexpected is_specialized for char32_t");
        static_assert(std::numeric_limits<char32_t>::min() == 0, "Unexpected min for char32_t");
        static_assert(std::numeric_limits<char32_t>::max() == UINT_LEAST32_MAX, "Unexpected max for char32_t");

        static_assert(std::numeric_limits<short>::is_specialized, "Unexpected is_specialized for short");
        static_assert(std::numeric_limits<short>::min() == SHRT_MIN, "Unexpected min for short");
        static_assert(std::numeric_limits<short>::max() == SHRT_MAX, "Unexpected max for short");

        static_assert(std::numeric_limits<unsigned short>::is_specialized, "Unexpected is_specialized for unsigned short");
        static_assert(std::numeric_limits<unsigned short>::min() == 0U, "Unexpected min for unsigned short");
        static_assert(std::numeric_limits<unsigned short>::max() == USHRT_MAX, "Unexpected max for unsigned short");

        static_assert(std::numeric_limits<int>::is_specialized, "Unexpected is_specialized for int");
        static_assert(std::numeric_limits<int>::min() == INT_MIN, "Unexpected min for int");
        static_assert(std::numeric_limits<int>::max() == INT_MAX, "Unexpected max for int");

        static_assert(std::numeric_limits<unsigned int>::is_specialized, "Unexpected is_specialized for unsigned int");
        static_assert(std::numeric_limits<unsigned int>::min() == 0U, "Unexpected min for unsigned int");
        static_assert(std::numeric_limits<unsigned int>::max() == UINT_MAX, "Unexpected max for unsigned int");

        static_assert(std::numeric_limits<long>::is_specialized, "Unexpected is_specialized for long");
        static_assert(std::numeric_limits<long>::min() == LONG_MIN, "Unexpected min for long");
        static_assert(std::numeric_limits<long>::max() == LONG_MAX, "Unexpected max for long");

        static_assert(std::numeric_limits<unsigned long>::is_specialized, "Unexpected is_specialized for unsigned long");
        static_assert(std::numeric_limits<unsigned long>::min() == 0U, "Unexpected min for unsigned long");
        static_assert(std::numeric_limits<unsigned long>::max() == ULONG_MAX, "Unexpected max for unsigned long");

        static_assert(std::numeric_limits<long long>::is_specialized, "Unexpected is_specialized for long long");
        static_assert(std::numeric_limits<long long>::min() == LLONG_MIN, "Unexpected min for long long");
        static_assert(std::numeric_limits<long long>::max() == LLONG_MAX, "Unexpected max for long long");

        static_assert(std::numeric_limits<unsigned long long>::is_specialized, "Unexpected is_specialized for unsigned long long");
        static_assert(std::numeric_limits<unsigned long long>::min() == 0U, "Unexpected min for unsigned long long");
        static_assert(std::numeric_limits<unsigned long long>::max() == ULLONG_MAX, "Unexpected max for unsigned long long");

        static_assert(std::numeric_limits<float>::is_specialized, "Unexpected is_specialized for float");
        static_assert(std::numeric_limits<float>::min() == FLT_MIN, "Unexpected min for float");
        static_assert(std::numeric_limits<float>::max() == FLT_MAX, "Unexpected max for float");

        static_assert(std::numeric_limits<double>::is_specialized, "Unexpected is_specialized for double");
        static_assert(std::numeric_limits<double>::min() == DBL_MIN, "Unexpected min for double");
        static_assert(std::numeric_limits<double>::max() == DBL_MAX, "Unexpected max for double");

        static_assert(std::numeric_limits<long double>::is_specialized, "Unexpected is_specialized for long double");
        static_assert(std::numeric_limits<long double>::min() == LDBL_MIN, "Unexpected min for long double");
        static_assert(std::numeric_limits<long double>::max() == LDBL_MAX, "Unexpected max for long double");
    }
}