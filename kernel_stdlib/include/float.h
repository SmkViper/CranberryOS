// This is a "system" file, so we get to use reserved identifiers
// NOLINTBEGIN(bugprone-reserved-identifier,cert-dcl37-c,cert-dcl51-cpp)
// We are using defines because this is a C (not C++) header
// NOLINTBEGIN(cppcoreguidelines-macro-usage)

#ifndef __KERNEL_STDLIB_FLOAT_H__
#define __KERNEL_STDLIB_FLOAT_H__

// #TODO: This is only partial
// same as GCC/Clang's definition - relies on the compiler defines that have double underscores

#define FLT_MIN __FLT_MIN__
#define FLT_MAX __FLT_MAX__

#define DBL_MIN __DBL_MIN__
#define DBL_MAX __DBL_MAX__

#define LDBL_MIN __LDBL_MIN__
#define LDBL_MAX __LDBL_MAX__

#endif // __KERNEL_STDLIB_FLOAT_H__

// NOLINTEND(cppcoreguidelines-macro-usage)
// NOLINTEND(bugprone-reserved-identifier,cert-dcl37-c,cert-dcl51-cpp)