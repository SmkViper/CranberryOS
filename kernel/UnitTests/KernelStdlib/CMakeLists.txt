target_sources(kernel8.elf
    PRIVATE
        ArrayTests.cpp
        BitsetTests.h BitsetTests.cpp
        BitTests.cpp
        CFloatTests.cpp
        CLimitsTests.cpp
        CStdDefTests.cpp
        CStdIntTests.cpp
        CStdLibTests.h CStdLibTests.cpp
        CStringTests.h CStringTests.cpp
        CWCharTests.cpp
        ExceptionTests.h ExceptionTests.cpp
        LimitsTests.cpp
        MemoryTests.h MemoryTests.cpp
        NewTests.h NewTests.cpp
        TypeInfoTests.h TypeInfoTests.cpp
        TypeTraitsTests.cpp
        UtilityTests.h UtilityTests.cpp
)