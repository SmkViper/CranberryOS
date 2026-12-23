#include "MemoryTests.h"

#include <bit>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <memory>
#include <type_traits>

#include "../Framework.h"

namespace UnitTests::KernelStdlib::Memory
{
    namespace
    {
        template<typename T>
        struct SpecialPtr
        {
            static constexpr SpecialPtr<T> pointer_to(T& arValue) { return SpecialPtr{ &arValue }; }

            T* pValue = nullptr;
        };

        template<typename T>
        struct FullSpecialPtr
        {
            using element_type = T const;
            using difference_type = int16_t;

            template<typename TU>
            using rebind = FullSpecialPtr<TU const>;

            static constexpr FullSpecialPtr<T> pointer_to(T& arValue) { return SpecialPtr{ &arValue }; }

            T* pValue = nullptr;
        };

        static_assert(
            std::is_same_v<
                std::pointer_traits<SpecialPtr<int>>::pointer,
                SpecialPtr<int>
            >, "Unexpected pointer"
        );
        static_assert(
            std::is_same_v<
                std::pointer_traits<int*>::pointer,
                int*
            >, "Unexpected pointer (C++ ptr)"
        );

        static_assert(
            std::is_same_v<
                std::pointer_traits<SpecialPtr<int>>::element_type,
                int
            >, "Unexpected element_type specialization result"
        );
        static_assert(
            std::is_same_v<
                std::pointer_traits<FullSpecialPtr<int>>::element_type,
                int const
            >, "Unexpected element_type"
        );
        static_assert(
            std::is_same_v<
                std::pointer_traits<int*>::element_type,
                int
            >, "Unexpected element_type result (C++ ptr)"
        );

        static_assert(
            std::is_same_v<
                std::pointer_traits<SpecialPtr<int>>::difference_type,
                std::ptrdiff_t
            >, "Unexpected difference_type fallback"
        );
        static_assert(
            std::is_same_v<
                std::pointer_traits<FullSpecialPtr<int>>::difference_type,
                int16_t
            >, "Unexpected difference_type"
        );
        static_assert(
            std::is_same_v<
                std::pointer_traits<int*>::difference_type,
                std::ptrdiff_t
            >, "Unexpected difference_type result (C++ ptr)"
        );

        static_assert(
            std::is_same_v<
                std::pointer_traits<SpecialPtr<int>>::rebind<float>,
                SpecialPtr<float>
            >, "Unexpected rebind fallback"
        );
        static_assert(
            std::is_same_v<
                std::pointer_traits<FullSpecialPtr<int>>::rebind<float>,
                FullSpecialPtr<float const>
            >, "Unexpected rebind"
        );
        static_assert(
            std::is_same_v<
                std::pointer_traits<int*>::rebind<float>,
                float*
            >, "Unexpected rebind (C++ ptr)"
        );

        template<template<class> class TFancy>
        constexpr bool PointerToGetsExpectedValue()
        {
            int local = 0;
            return TFancy<int>::pointer_to(local).pValue == &local;
        }

        static_assert(PointerToGetsExpectedValue<SpecialPtr>(), "Unexpected pointer_to");

        // a "full" allocator that defines everything to ensure that allocator_traits uses custom overrides
        template<typename T>
        struct FullAllocator
        {
            using value_type = T;
            using pointer = SpecialPtr<T>;
            using const_pointer = SpecialPtr<float const>; // ensure we're not using pointer_traits
            using void_pointer = SpecialPtr<float>; // ensure we're not using pointer_traits
            using const_void_pointer = SpecialPtr<double>; // ensure we're not using pointer_traits
            // skipping difference_type and size type since std::allocator defines them, so this is the fallback

            using propagate_on_container_copy_assignment = std::true_type;
            // skipping move_assignment one since std::allocator defines it, so this is the fallback
            using propagate_on_container_swap = std::true_type;
            // skipping is_always_equal since std::allocator defines it, so this is the fallback
            using is_always_equal = std::false_type;

            template<class U>
            struct rebind
            {
                using other = FullAllocator<int const>;
            };

            static constexpr std::size_t ExpectedMaxSizeC = 16U;
            static constexpr std::size_t max_size() noexcept
            {
                return ExpectedMaxSizeC;
            }
        };

        // std::allocator is basically a minimal allocator, so we can use it to ensure that allocator_traits is
        // exposing appropriate fallbacks

        static_assert(
            std::is_same_v<
                std::allocator_traits<std::allocator<int>>::allocator_type,
                std::allocator<int>
            >, "Unexpected allocator_type"
        );

        static_assert(
            std::is_same_v<
                std::allocator_traits<std::allocator<int>>::value_type,
                int
            >, "Unexpected value_type"
        );

        static_assert(
            std::is_same_v<
                std::allocator_traits<std::allocator<int>>::pointer,
                int*
            >, "Unexpected pointer fallback"
        );
        static_assert(
            std::is_same_v<
                std::allocator_traits<FullAllocator<int>>::pointer,
                SpecialPtr<int>
            >, "Unexpected pointer"
        );

        static_assert(
            std::is_same_v<
                std::allocator_traits<std::allocator<int>>::const_pointer,
                int const*
            >, "Unexpected const_pointer fallback"
        );
        static_assert(
            std::is_same_v<
                std::allocator_traits<FullAllocator<int>>::const_pointer,
                SpecialPtr<float const>
            >, "Unexpected const_pointer"
        );

        static_assert(
            std::is_same_v<
                std::allocator_traits<std::allocator<int>>::void_pointer,
                void*
            >, "Unexpected void_pointer fallback"
        );
        static_assert(
            std::is_same_v<
                std::allocator_traits<FullAllocator<int>>::void_pointer,
                SpecialPtr<float>
            >, "Unexpected void_pointer"
        );

        static_assert(
            std::is_same_v<
                std::allocator_traits<std::allocator<int>>::const_void_pointer,
                void const*
            >, "Unexpected const_void_pointer fallback"
        );
        static_assert(
            std::is_same_v<
                std::allocator_traits<FullAllocator<int>>::const_void_pointer,
                SpecialPtr<double>
            >, "Unexpected const_void_pointer"
        );

        // in this case, std::allocator defines it, so we let FullAllocator be the fallback
        static_assert(
            std::is_same_v<
                std::allocator_traits<FullAllocator<int>>::difference_type,
                std::ptrdiff_t
            >, "Unexpected difference_type fallback"
        );
        static_assert(
            std::is_same_v<
                std::allocator_traits<std::allocator<int>>::difference_type,
                std::ptrdiff_t
            >, "Unexpected difference_type"
        );

        // in this case, std::allocator defines it, so we let FullAllocator be the fallback
        static_assert(
            std::is_same_v<
                std::allocator_traits<FullAllocator<int>>::size_type,
                std::size_t
            >, "Unexpected size_type fallback"
        );
        static_assert(
            std::is_same_v<
                std::allocator_traits<std::allocator<int>>::size_type,
                std::size_t
            >, "Unexpected size_type"
        );

        static_assert(
            std::is_same_v<
                std::allocator_traits<std::allocator<int>>::propagate_on_container_copy_assignment,
                std::false_type
            >, "Unexpected propagate_on_container_copy_assignment fallback"
        );
        static_assert(
            std::is_same_v<
                std::allocator_traits<FullAllocator<int>>::propagate_on_container_copy_assignment,
                std::true_type
            >, "Unexpected propagate_on_container_copy_assignment"
        );

        // in this case, std::allocator defines it, so we let FullAllocator be the fallback
        static_assert(
            std::is_same_v<
                std::allocator_traits<FullAllocator<int>>::propagate_on_container_move_assignment,
                std::false_type
            >, "Unexpected propagate_on_container_move_assignment fallback"
        );
        static_assert(
            std::is_same_v<
                std::allocator_traits<std::allocator<int>>::propagate_on_container_move_assignment,
                std::true_type
            >, "Unexpected propagate_on_container_move_assignment"
        );

        static_assert(
            std::is_same_v<
                std::allocator_traits<std::allocator<int>>::propagate_on_container_swap,
                std::false_type
            >, "Unexpected propagate_on_container_swap fallback"
        );
        static_assert(
            std::is_same_v<
                std::allocator_traits<FullAllocator<int>>::propagate_on_container_swap,
                std::true_type
            >, "Unexpected propagate_on_container_swap"
        );

        static_assert(
            std::is_same_v<
                std::allocator_traits<std::allocator<int>>::is_always_equal,
                std::true_type
            >, "Unexpected is_always_equal fallback"
        );
        static_assert(
            std::is_same_v<
                std::allocator_traits<FullAllocator<int>>::is_always_equal,
                std::false_type
            >, "Unexpected is_always_equal"
        );

        static_assert(
            std::is_same_v<
                std::allocator_traits<std::allocator<int>>::rebind_alloc<float>,
                std::allocator<float>
            >, "Unexpected rebind_alloc fallback"
        );
        static_assert(
            std::is_same_v<
                std::allocator_traits<FullAllocator<int>>::rebind_alloc<float>,
                FullAllocator<int const>
            >, "Unexpected rebind_alloc"
        );

        static_assert(
            std::is_same_v<
                std::allocator_traits<std::allocator<int>>::rebind_traits<float>,
                std::allocator_traits<std::allocator<float>>
            >, "Unexpected rebind_traits with rebind_alloc fallback"
        );
        static_assert(
            std::is_same_v<
                std::allocator_traits<FullAllocator<int>>::rebind_traits<float>,
                std::allocator_traits<FullAllocator<int const>>
            >, "Unexpected rebind_traits"
        );

        static_assert(
            std::allocator_traits<std::allocator<int>>::max_size(std::allocator<int>{}) == std::numeric_limits<std::size_t>::max() / sizeof(int),
            "Unexpected max_size fallback"
        );
        static_assert(
            std::allocator_traits<FullAllocator<int>>::max_size(FullAllocator<int>{}) == FullAllocator<int>::ExpectedMaxSizeC,
            "Unexpected max_size"
        );

        /**
         * Testing construct_at/destroy_at behavior
         */
        void ConstructAtDestroyAt()
        {
            // NOLINTBEGIN(cppcoreguidelines-avoid-magic-numbers,readability-magic-numbers)
            int counter = 0;
            struct TestStruct // NOLINT(cppcoreguidelines-special-member-functions,hicpp-special-member-functions)
            {
                TestStruct() = default;
                TestStruct(int const aFirst, float const aSecond) // NOLINT(bugprone-easily-swappable-parameters)
                    : I{ aFirst }
                    , F{ aSecond }
                {}

                ~TestStruct()
                {
                    ++(*pCounter);
                }

                int I = 10;
                float F = 1.5F;
                int* pCounter = nullptr;
            };

            auto allocator = std::allocator<TestStruct>{};
            auto* const pmemory = allocator.allocate(1);

            std::construct_at(pmemory);
            EmitTestResult((pmemory->I == 10) && (pmemory->F == 1.5F), "construct_at no params");
            
            pmemory->pCounter = &counter;
            std::destroy_at(pmemory);
            EmitTestResult(counter == 1, "destroy_at called destructor");

            std::construct_at(pmemory, 50, 2.25F);
            EmitTestResult((pmemory->I == 50) && (pmemory->F == 2.25F), "construct_at with params");
            pmemory->pCounter = &counter;
            std::destroy_at(pmemory);

            allocator.deallocate(pmemory, 1);

            // NOLINTEND(cppcoreguidelines-avoid-magic-numbers,readability-magic-numbers)
        }

        /**
         * Testing allocator allocate/delete behavior
         */
        void AllocatorAllocateDelete()
        {
            // the entire point of this test is memory management, so silence the linter here
            // NOLINTBEGIN(cppcoreguidelines-owning-memory,cppcoreguidelines-no-malloc,hicpp-no-malloc)

            auto allocator = std::allocator<uint32_t>{};

            auto* const pmemory = allocator.allocate(1);
            EmitTestResult(pmemory != nullptr, "allocator::allocate returns non-null");

            // read/write to ensure we have access to the memory
            constexpr auto testValue = 0xFEFE'ABCDU;
            std::construct_at(pmemory, testValue);
            EmitTestResult(*pmemory == testValue, "allocator memory read/write");

            std::destroy_at(pmemory);
            allocator.deallocate(pmemory, 1);

            // NOLINTEND(cppcoreguidelines-owning-memory,cppcoreguidelines-no-malloc,hicpp-no-malloc)
        }

        /**
         * Testing allocator allocate/delete array behavior
         */
        void AllocatorAllocateDeleteArray()
        {
            // the entire point of this test is memory management, so silence the linter here
            // NOLINTBEGIN(cppcoreguidelines-owning-memory,cppcoreguidelines-no-malloc,hicpp-no-malloc)

            auto allocator = std::allocator<uint32_t>{};
            constexpr auto arraySizeC = 10U;

            auto* const pmemory = allocator.allocate(arraySizeC);
            EmitTestResult(pmemory != nullptr, "allocator::allocate array returns non-null");
            
            // our allocator will allocate after the previous one, so if this gets bashed, then the first call likely
            // didn't allocate enough memory
            constexpr auto guardValueC = 0xFEFE'FEFEU;
            auto* const pguardBytes = allocator.allocate(1);
            auto volatile* const pvolatileGuard = std::construct_at(pguardBytes, guardValueC);

            // read/write to ensure we have access to the memory
            auto mismatchedReads = 0U;
            for (auto curIndex = 0U; curIndex < arraySizeC; ++curIndex)
            {
                std::construct_at(&pmemory[curIndex], curIndex); // NOLINT(cppcoreguidelines-pro-bounds-pointer-arithmetic)
            }
            for (auto curIndex = 0U; curIndex < arraySizeC; ++curIndex)
            {
                if (pmemory[curIndex] != curIndex) // NOLINT(cppcoreguidelines-pro-bounds-pointer-arithmetic)
                {
                    ++mismatchedReads;
                }
            }
            EmitTestResult(mismatchedReads == 0, "allocator array memory read/write");

            EmitTestResult(*pvolatileGuard == guardValueC, "allocator array allocated enough - guard clean");

            std::destroy_at(pguardBytes);
            allocator.deallocate(pguardBytes, 1);
            
            for (auto curIndex = 0U; curIndex < arraySizeC; ++curIndex)
            {
                std::destroy_at(&pmemory[curIndex]); // NOLINT(cppcoreguidelines-pro-bounds-pointer-arithmetic)
            }
            allocator.deallocate(pmemory, arraySizeC);

            // NOLINTEND(cppcoreguidelines-owning-memory,cppcoreguidelines-no-malloc,hicpp-no-malloc)
        }

        /**
         * Testing allocator_traits allocate->construct/destroy->delete behavior
         */
        void TraitsAllocateConstructDestroyDelete()
        {
            // the entire point of this test is memory management, so silence the linter here
            // NOLINTBEGIN(cppcoreguidelines-owning-memory,cppcoreguidelines-no-malloc,hicpp-no-malloc)

            int destroyCount = 0;
            struct TestStruct // NOLINT(cppcoreguidelines-special-member-functions,hicpp-special-member-functions)
            {
                TestStruct() = default;
                explicit TestStruct(unsigned int aValue) : Value{ aValue } {}
                ~TestStruct() { ++(*pCounter); }

                int* pCounter = nullptr;
                unsigned int Value = 0;
            };

            auto allocator = std::allocator<TestStruct>{};
            using traits = std::allocator_traits<decltype(allocator)>;

            auto* const pmemory = traits::allocate(allocator, 1);
            EmitTestResult(pmemory != nullptr, "allocator_traits::allocate returns non-null");

            // read/write to ensure we have access to the memory
            constexpr auto testValue = 0xFEFE'ABCDU;
            traits::construct(allocator, pmemory, testValue);
            EmitTestResult(pmemory->Value == testValue, "allocator_traits::construct called constructor");

            pmemory->pCounter = &destroyCount;
            traits::destroy(allocator, pmemory);
            EmitTestResult(destroyCount == 1, "allocator_traits::destroy called destructor");

            traits::deallocate(allocator, pmemory, 1);

            // NOLINTEND(cppcoreguidelines-owning-memory,cppcoreguidelines-no-malloc,hicpp-no-malloc)
        }

        struct TestHintedAllocator
        {
            using value_type = unsigned int;

            [[nodiscard]] value_type* allocate(std::size_t const aCount) const
            {
                EmitTestResult(pExpectedHint == nullptr, "HintedAllocator expects no hint");
                return std::allocator<value_type>{}.allocate(aCount);
            }

            [[nodiscard]] value_type* allocate(std::size_t const aCount, void const* const apHint) const
            {
                EmitTestResult(pExpectedHint == apHint, "HintedAllocator expects hint");
                return std::allocator<value_type>{}.allocate(aCount);
            }

            void deallocate(value_type* const apPtr, std::size_t const aCount) const // NOLINT(readability-convert-member-functions-to-static)
            {
                std::allocator<value_type>{}.deallocate(apPtr, aCount);
            }

            template<class... TArgs>
            void construct(value_type* const apInt, TArgs&&... arrArgs)
            {
                std::construct_at(apInt, std::forward<TArgs>(arrArgs)...);
                ++ConstructCallCount;
            }

            void destroy(value_type* const apInt)
            {
                std::destroy_at(apInt);
                ++DestroyCallCount;
            }

            void const* pExpectedHint = nullptr; // if null, we don't expect a hint
            unsigned int ConstructCallCount = 0;
            unsigned int DestroyCallCount = 0;
        };

        /**
         * Testing allocator_traits allocate (with hint)/delete behavior
         */
        void TraitsAllocateHintDelete()
        {
            // the entire point of this test is memory management, so silence the linter here
            // NOLINTBEGIN(cppcoreguidelines-owning-memory,cppcoreguidelines-no-malloc,hicpp-no-malloc)

            auto allocator = TestHintedAllocator{};
            using traits = std::allocator_traits<decltype(allocator)>;

            auto* const pmemory = traits::allocate(allocator, 1);
            EmitTestResult(pmemory != nullptr, "allocator_traits::allocate (hinted allocator) returns non-null");

            // read/write to ensure we have access to the memory
            constexpr auto testValue = 0xFEFE'ABCDU;
            traits::construct(allocator, pmemory, testValue);
            EmitTestResult(*pmemory == testValue, "allocator_traits (hinted allocator) memory read/write");
            EmitTestResult(allocator.ConstructCallCount == 1, "allocator_traits::construct called overridden construct");

            traits::destroy(allocator, pmemory);
            EmitTestResult(allocator.DestroyCallCount == 1, "allocator_traits::destroy called overridden destroy");
            traits::deallocate(allocator, pmemory, 1);

            auto const expectedHint = static_cast<uintptr_t>(0x1U);
            allocator.pExpectedHint = std::bit_cast<void const*>(expectedHint);
            auto* const phintedMemory = traits::allocate(allocator, 1, allocator.pExpectedHint);
            EmitTestResult(phintedMemory != nullptr, "allocator_traits::allocate (hinted allocator with hint) returns non-null");

            traits::construct(allocator, phintedMemory, testValue);
            EmitTestResult(*phintedMemory == testValue, "allocator_traits (hinted allocator with hint) memory read/write");

            traits::destroy(allocator, pmemory);
            traits::deallocate(allocator, phintedMemory, 1);

            // NOLINTEND(cppcoreguidelines-owning-memory,cppcoreguidelines-no-malloc,hicpp-no-malloc)
        }

        /**
         * Testing allocator_traits select_on_container_copy_construction behavior
         */
        void TraitsSelectOnContainerCopyConstruction()
        {
            auto sourceStdAllocator = std::allocator<int>{};
            using stdTraits = std::allocator_traits<decltype(sourceStdAllocator)>;

            auto copyStdAllocator = stdTraits::select_on_container_copy_construction(sourceStdAllocator);
            // granted, this will never fail because all of these compare equal, but they have no state to copy anyway,
            // so this is more a "does it compile" for allocators without the customization point
            EmitTestResult(copyStdAllocator == sourceStdAllocator, "allocator_traits standard allocator copy");

            struct TestAllocator
            {
                explicit TestAllocator(int const aData) : Data{ aData } {}

                using value_type = int;

                [[nodiscard]] TestAllocator select_on_container_copy_construction() const
                {
                    auto copy = *this;
                    ++copy.Data; // make sure this function was called rather than a simple copy
                    return copy;
                }

                int Data = 0;
            };

            auto sourceCustomAllocator = TestAllocator{ 1 };
            using customTraits = std::allocator_traits<decltype(sourceCustomAllocator)>;
            
            auto copyCustomAllocator = customTraits::select_on_container_copy_construction(sourceCustomAllocator);
            EmitTestResult(copyCustomAllocator.Data == (sourceCustomAllocator.Data + 1), "allocator_traits custom allocator copy");
        }
    }

    void Run()
    {
        ConstructAtDestroyAt();
        AllocatorAllocateDelete();
        AllocatorAllocateDeleteArray();
        TraitsAllocateConstructDestroyDelete();
        TraitsAllocateHintDelete();
        TraitsSelectOnContainerCopyConstruction();
    }
}