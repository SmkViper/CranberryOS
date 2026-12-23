// This is a "system" file, so we get to use reserved identifiers
// NOLINTBEGIN(bugprone-reserved-identifier,cert-dcl37-c,cert-dcl51-cpp)
// We are using defines and typedef because this is a C (not C++) header
// NOLINTBEGIN(cppcoreguidelines-macro-usage, cppcoreguidelines-macro-to-enum, modernize-macro-to-enum, modernize-use-using)

#ifndef __KERNEL_STDLIB_WCHAR_H__
#define __KERNEL_STDLIB_WCHAR_H__

// #TODO: Implement the rest

#ifndef __WCHAR_MAX__
    #error "__WCHAR_MAX__ not defined - needed for the wchar limits"
#endif // !__WCHAR_MAX__
#ifndef __WCHAR_MIN__
    // Clang doesn't seem to provide this macro for now
    #if __WCHAR_MAX__ == 0xFFFF'FFFF // unsigned wchar_t
        #define __WCHAR_MIN__ 0U
    #elif __WCHAR_MAX__ == 0x7FFF'FFF // signed wchar_t
        #define __WCHAR_MIN__ 0x8000'0000
    #else
        #error "Invalid __WCHAR_MAX__"
    #endif
#endif // !__WCHAR_MIN__

#define WCHAR_MIN __WCHAR_MIN__
#define WCHAR_MAX __WCHAR_MAX__

#endif // __KERNEL_STDLIB_WCHAR_H__

// NOLINTEND(cppcoreguidelines-macro-usage, cppcoreguidelines-macro-to-enum, modernize-macro-to-enum, modernize-use-using)
// NOLINTEND(bugprone-reserved-identifier,cert-dcl37-c,cert-dcl51-cpp)