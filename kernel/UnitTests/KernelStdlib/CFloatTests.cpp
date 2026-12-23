#include <bit>
#include <cfloat>

namespace UnitTests::KernelStdlib::CFloat
{
    namespace
    {
        // NOLINTBEGIN(cppcoreguidelines-avoid-magic-numbers,readability-magic-numbers)
        // These are obviously set up for a specific platform and will have to be updated if we ever port to one where
        // these are no longer true
        static_assert(FLT_MIN == std::bit_cast<float>(0b0'00000001'00000000000000000000000), "Unexpected FLT_MIN"); 
        static_assert(FLT_MAX == std::bit_cast<float>(0b0'11111110'11111111111111111111111), "Unexpected FLT_MAX");

        static_assert(DBL_MIN == std::bit_cast<double>(0x0010'0000'0000'0000), "Unexpected DBL_MIN"); 
        static_assert(DBL_MAX == std::bit_cast<double>(0x7FEF'FFFF'FFFF'FFFF), "Unexpected DBL_MAX"); 

        // 0x0001'0000'0000'0000'0000'0000'0000'0000
        static_assert(LDBL_MIN == 3.3621031431120935062626778173217526026e-4932L, "Unexpected LDBL_MIN");
        // 0x7FFE'FFFF'FFFF'FFFF'FFFF'FFFF'FFFF'FFFF
        static_assert(LDBL_MAX == 1.1897314953572317650857593266280070162e4932L, "Unexpected LDBL_MAX"); 
        // NOLINTEND(cppcoreguidelines-avoid-magic-numbers,readability-magic-numbers)
    }
}