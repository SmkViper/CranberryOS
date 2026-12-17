#include <string.h>

extern "C"
{
    void* memcpy(void* __apDest, const void* __apSource, size_t __aCount)
    {
        auto const pdestBytes = reinterpret_cast<char*>(__apDest);
        auto const psourceBytes = reinterpret_cast<char const*>(__apSource);
        for (auto curByte = 0u; curByte < __aCount; ++curByte)
        {
            pdestBytes[curByte] = psourceBytes[curByte];
        }
        return __apDest;
    }

    void* memset(void* const __apDest, int const __aChar, size_t const __aCount)
    {
        auto const pdestBytes = reinterpret_cast<char*>(__apDest);
        for (auto curItem = static_cast<size_t>(0u); curItem < __aCount; ++curItem)
        {
            pdestBytes[curItem] = static_cast<char>(__aChar);
        }
        return __apDest;
    }

    int strcmp(char const* const __apLHS, char const* const __apRHS)
    {
        auto retVal = 0;
        auto pcurLHS = __apLHS;
        auto pcurRHS = __apRHS;

        auto endOfString = [](char const* const apStrPos) {return *apStrPos == '\0';};

        while (!endOfString(pcurLHS) && !endOfString(pcurRHS) && (retVal == 0))
        {
            retVal = (static_cast<int>(*pcurLHS) - static_cast<int>(*pcurRHS));
            ++pcurLHS;
            ++pcurRHS;
        }
        if ((retVal == 0) && (endOfString(pcurLHS) != endOfString(pcurRHS)))
        {
            retVal = endOfString(pcurLHS) ? -1 : 1;
        }
        return retVal;
    }

    int strncmp(char const* const __apLHS, char const* const __apRHS, size_t const __aSize)
    {
        auto retVal = 0;
        auto pcurLHS = __apLHS;
        auto pcurRHS = __apRHS;
        auto remainingSize = __aSize;

        auto endOfString = [](char const* const apStrPos) {return *apStrPos == '\0';};

        while (!endOfString(pcurLHS) && !endOfString(pcurRHS) && (remainingSize > 0) && (retVal == 0))
        {
            retVal = (static_cast<int>(*pcurLHS) - static_cast<int>(*pcurRHS));
            ++pcurLHS;
            ++pcurRHS;
            --remainingSize;
        }
        if ((retVal == 0) && (remainingSize != 0) && (endOfString(pcurLHS) != endOfString(pcurRHS)))
        {
            retVal = endOfString(pcurLHS) ? -1 : 1;
        }
        return retVal;
    }

    size_t strlen(char const* const __apStr)
    {
        auto pend = __apStr;
        for (; *pend != 0; ++pend) {}
        return static_cast<size_t>(pend - __apStr);
    }
}