// This is a "system" file, so we get to use reserved identifiers
// NOLINTBEGIN(bugprone-reserved-identifier,cert-dcl37-c,cert-dcl51-cpp)

#ifndef __KERNEL_STDLIB_STRING_H__
#define __KERNEL_STDLIB_STRING_H__

#include <stddef.h>

extern "C"
{
    /**
     * Copies bytes from source to destination
     * 
     * @param __apDest Pointer to the memory to copy to
     * @param __apSource Pointer to memory to copy from
     * @param __aCount Number of bytes to copy
     * 
     * @return The destination pointer
     */
    void* memcpy(void* __apDest, void const* __apSource, size_t __aCount);

    /**
     * Fills the specified memory with the given value
     * 
     * @param __apDest Pointer to the memory to fill
     * @param __aChar The character to fill the memory with
     * @param __aCount The number of bytes to fill
     * 
     * @return The given pointer
     */
    void* memset(void* __apDest, int __aChar, size_t __aCount);

    /**
     * Compare two zero-terminated strings
     * 
     * @param __apLHS Left-hand string to compare
     * @param __apRHS Right-hand string to compare
     * 
     * @return 0 if they are equal, negative if LHS appears before RHS in lexicographical order, positive if LHS appears
     *         after RHS in lexicographical order
     */
    int strcmp(char const* __apLHS, char const* __apRHS);

    /**
     * Compare two possibly zero-terminated strings up to a maximum count
     * 
     * @param __apLHS Left-hand string to compare
     * @param __apRHS Right-hand string to compare
     * @param __aCount Maximum number of characters to compare
     * 
     * @return 0 if they are equal, negative if LHS appears before RHS in lexicographical order, positive if LHS appears
     *         after RHS in lexicographical order
     */
    int strncmp(char const* __apLHS, char const* __apRHS, size_t __aCount);

    /**
     * Obtain the length of a string, not including the null character
     * 
     * @param __apStr String to get the length of. UB if apStr is null
     * @return The length of the string, minus the terminator
    */
    size_t strlen(char const* __apStr);
}

#endif // __KERNEL_STDLIB_STRING_H__

// NOLINTEND(bugprone-reserved-identifier,cert-dcl37-c,cert-dcl51-cpp)