#include <cstdint>
#include <type_traits>

// NOLINTBEGIN(cppcoreguidelines-avoid-magic-numbers,readability-magic-numbers)
namespace UnitTests::KernelStdlib::TypeTraits
{
    namespace
    {
        ///////////////////////////////////////////////////////////////////////
        // std::integral_constant
        ///////////////////////////////////////////////////////////////////////

        static_assert(std::is_same_v<std::integral_constant<uint32_t, 10U>::value_type, uint32_t>, "Unexpected integral_constant::value_type");
        static_assert(std::is_same_v<std::integral_constant<uint32_t, 10U>::type, std::integral_constant<uint32_t, 10U>>, "Unexpected integral_constant::type");
        static_assert(std::integral_constant<uint32_t, 10U>::value == 10U, "Unexpected integral_constant::value");
        static_assert(static_cast<uint32_t>(std::integral_constant<uint32_t, 10U>{}) == 10U, "Unexpected integral_constant value via cast operation");
        static_assert(std::integral_constant<uint32_t, 10U>{}() == 10U, "Unexpected integral_constant value via invoke operation");

        ///////////////////////////////////////////////////////////////////////
        // std::bool_constant/true_type/false_type
        ///////////////////////////////////////////////////////////////////////

        static_assert(std::is_same_v<std::true_type::value_type, bool>, "Unexpected true_type::value_type");
        static_assert(std::true_type::value, "Unexpected true_type::value");
        static_assert(std::is_same_v<std::false_type::value_type, bool>, "Unexpected true_type::value_type");
        static_assert(!std::false_type::value, "Unexpected false_type::value");

        ///////////////////////////////////////////////////////////////////////
        // std::is_same
        ///////////////////////////////////////////////////////////////////////

        static_assert(std::is_same_v<uint32_t, uint32_t>, "Unexpected result for is_same with same types");
        static_assert(!std::is_same_v<uint32_t, int32_t>, "Unexpected result for is_same with different types");

        ///////////////////////////////////////////////////////////////////////
        // std::is_const
        ///////////////////////////////////////////////////////////////////////

        static_assert(std::is_const_v<const int>, "Unexpected result for is_const with const type");
        static_assert(!std::is_const_v<int>, "Unexpected result for is_const with non-const type");
        static_assert(!std::is_const_v<const int*>, "Unexpected result for is_const with non-const type (with non-top-level const)");

        ///////////////////////////////////////////////////////////////////////
        // std::is_reference
        ///////////////////////////////////////////////////////////////////////

        static_assert(std::is_reference_v<int&>, "Unexpected result for is_reference with lvalue reference type");
        static_assert(std::is_reference_v<int&&>, "Unexpected result for is_reference with rvaule reference type");
        static_assert(!std::is_reference_v<int>, "Unexpected result for is_reference with non-reference type");

        ///////////////////////////////////////////////////////////////////////
        // std::is_lvalue_reference
        ///////////////////////////////////////////////////////////////////////

        static_assert(std::is_lvalue_reference_v<int&>, "Unexpected result for is_lvalue_reference with lvalue reference type");
        static_assert(!std::is_lvalue_reference_v<int&&>, "Unexpected result for is_lvalue_reference with rvaule reference type");
        static_assert(!std::is_lvalue_reference_v<int>, "Unexpected result for is_lvalue_reference with non-reference type");

        ///////////////////////////////////////////////////////////////////////
        // std::is_array
        ///////////////////////////////////////////////////////////////////////

        // NOLINTBEGIN(cppcoreguidelines-avoid-c-arrays,hicpp-avoid-c-arrays,modernize-avoid-c-arrays)
        static_assert(std::is_array_v<int[]>, "Unexpected result for is_array with array type");
        static_assert(std::is_array_v<int[5]>, "Unexpected result for is_array with bounded array type");
        static_assert(!std::is_array_v<int*>, "Unexpected result for is_array with non-array type");
        // NOLINTEND(cppcoreguidelines-avoid-c-arrays,hicpp-avoid-c-arrays,modernize-avoid-c-arrays)

        ///////////////////////////////////////////////////////////////////////
        // std::is_function
        ///////////////////////////////////////////////////////////////////////

        struct DummyStruct
        {
            [[nodiscard]] int MemberFunction() const;
        };

        // Function is only used for static_assert tests, so suppress the warning that it will not be emitted
#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Wunneeded-internal-declaration"
        int DummyFunction();
#pragma clang diagnostic pop

        template<typename>
        struct PointerMemberTraits {};
        template<class T, class U>
        struct PointerMemberTraits<U T::*>
        {
            using member_type = U;
        };

        static_assert(std::is_function_v<decltype(DummyFunction)>, "Unexpected result for is_function with function");
        static_assert(std::is_function_v<int(int)>, "Unexpected result for is_function with function");
        static_assert(std::is_function_v<PointerMemberTraits<decltype(&DummyStruct::MemberFunction)>::member_type>, "Unexpected result for is_function with member function");
        static_assert(!std::is_function_v<DummyStruct>, "Unexpected result for is_function with struct");
        static_assert(!std::is_function_v<int>, "Unexpected result for is_function with base type");
        static_assert(!std::is_function_v<int&>, "Unexpected result for is_function with reference");
        static_assert(!std::is_function_v<int(*)(int)>, "Unexpected result for is_function with pointer to function");

        ///////////////////////////////////////////////////////////////////////
        // std::is_trivially_copyable
        ///////////////////////////////////////////////////////////////////////

        struct TrivialStruct
        {
            int x = 0;
            float y = 0.0F;
        };
        struct TrivialChild: public TrivialStruct
        {
            char z = 'a';
        };
        // Disabling linting for these structs because they're only used for testing is_trivially_copyable
        // NOLINTNEXTLINE(cppcoreguidelines-special-member-functions,hicpp-special-member-functions)
        struct NonTrivialStruct
        {
            ~NonTrivialStruct() {} // NOLINT(hicpp-use-equals-default,modernize-use-equals-default)
            int x = 0;
            float y = 0.0F;
        };
        // NOLINTNEXTLINE(cppcoreguidelines-special-member-functions,hicpp-special-member-functions)
        struct VirtualStruct
        {
            virtual ~VirtualStruct() = default;
            virtual int f() { return x; }
            int x = 0;
        };

        static_assert(std::is_trivially_copyable_v<int>, "Unexpected result from is_trivially_copyable with scalar type");
        static_assert(std::is_trivially_copyable_v<int*>, "Unexpected result from is_trivially_copyable with pointer type");
        static_assert(std::is_trivially_copyable_v<TrivialChild>, "Unexpected result from is_trivially_copyable with trivial struct");
        static_assert(!std::is_trivially_copyable_v<NonTrivialStruct>, "Unexpected result from is_trivially_copyable with non-trivial struct");
        static_assert(!std::is_trivially_copyable_v<VirtualStruct>, "Unexpected result from is_trivially_copyable with struct with virtual");

        ///////////////////////////////////////////////////////////////////////
        // std::is_empty
        ///////////////////////////////////////////////////////////////////////

        struct EmptyStruct {};
        struct VirtualBaseStruct : virtual EmptyStruct {};
        // NOLINTNEXTLINE(cppcoreguidelines-special-member-functions,hicpp-special-member-functions)
        struct StructWithVirtual
        {
            virtual ~StructWithVirtual() = default;
            virtual void Foo() {};
        };
        struct StructWithData { int i = 0; };
        struct StructWithZeroBitField { int : 0; };
        union EmptyUnion {}; // always non-empty, even though it has no members

        static_assert(std::is_empty_v<EmptyStruct>, "Unexpected result from is_empty with empty struct");
        static_assert(!std::is_empty_v<VirtualBaseStruct>, "Unexpected result from is_empty with struct with virtual base");
        static_assert(!std::is_empty_v<StructWithVirtual>, "Unexpected result from is_empty with struct with virtual member");
        static_assert(!std::is_empty_v<StructWithData>, "Unexpected result from is_empty with struct with data");
        static_assert(std::is_empty_v<StructWithZeroBitField>, "Unexpected result from is_empty with struct containing only a zero sized bit-field");
        static_assert(!std::is_empty_v<EmptyUnion>, "Unexpected result from is_empty with empty union");

        ///////////////////////////////////////////////////////////////////////
        // std::is_bounded_array
        ///////////////////////////////////////////////////////////////////////

        // NOLINTBEGIN(cppcoreguidelines-avoid-c-arrays,hicpp-avoid-c-arrays,modernize-avoid-c-arrays)
        static_assert(!std::is_bounded_array_v<int>, "Unexpected result from is_bounded_array with non-array");
        static_assert(!std::is_bounded_array_v<int*>, "Unexpected result from is_bounded_array with pointer");
        static_assert(!std::is_bounded_array_v<int[]>, "Unexpected result from is_bounded_array with unbounded array");
        static_assert(std::is_bounded_array_v<int[10]>, "Unexpected result from is_bounded_array with bounded array");
        // NOLINTEND(cppcoreguidelines-avoid-c-arrays,hicpp-avoid-c-arrays,modernize-avoid-c-arrays)

        ///////////////////////////////////////////////////////////////////////
        // std::is_unbounded_array
        ///////////////////////////////////////////////////////////////////////

        // NOLINTBEGIN(cppcoreguidelines-avoid-c-arrays,hicpp-avoid-c-arrays,modernize-avoid-c-arrays)
        static_assert(!std::is_unbounded_array_v<int>, "Unexpected result from is_unbounded_array with non-array");
        static_assert(!std::is_unbounded_array_v<int*>, "Unexpected result from is_unbounded_array with pointer");
        static_assert(std::is_unbounded_array_v<int[]>, "Unexpected result from is_unbounded_array with unbounded array");
        static_assert(!std::is_unbounded_array_v<int[10]>, "Unexpected result from is_unbounded_array with bounded array");
        // NOLINTEND(cppcoreguidelines-avoid-c-arrays,hicpp-avoid-c-arrays,modernize-avoid-c-arrays)

        ///////////////////////////////////////////////////////////////////////
        // std::type_identity
        ///////////////////////////////////////////////////////////////////////

        static_assert(std::is_same_v<std::type_identity_t<int>, int>, "Unexpected result from type_identity");

        ///////////////////////////////////////////////////////////////////////
        // std::make_signed
        ///////////////////////////////////////////////////////////////////////

        enum TestUnsignedEnum : uint16_t {};

        static_assert(std::is_same_v<std::make_signed_t<unsigned char>, signed char>, "Unexpected result from make_signed for unsigned char");
        static_assert(std::is_same_v<std::make_signed_t<unsigned short>, short>, "Unexpected result from make_signed for unsigned short");
        static_assert(std::is_same_v<std::make_signed_t<unsigned int>, int>, "Unexpected result from make_signed for unsigned int");
        static_assert(std::is_same_v<std::make_signed_t<unsigned long>, long>, "Unexpected result from make_signed for unsigned long");
        static_assert(std::is_same_v<std::make_signed_t<unsigned long long>, long long>, "Unexpected result from make_signed for unsigned long long");
        static_assert(std::is_same_v<std::make_signed_t<TestUnsignedEnum>, int16_t>, "Unexpected result from make_signed for unsigned enum");

        ///////////////////////////////////////////////////////////////////////
        // std::make_unsigned
        ///////////////////////////////////////////////////////////////////////

        enum TestSignedEnum : int16_t {};

        static_assert(std::is_same_v<std::make_unsigned_t<signed char>, unsigned char>, "Unexpected result from make_unsigned for signed char");
        static_assert(std::is_same_v<std::make_unsigned_t<short>, unsigned short>, "Unexpected result from make_unsigned for short");
        static_assert(std::is_same_v<std::make_unsigned_t<int>, unsigned int>, "Unexpected result from make_unsigned for int");
        static_assert(std::is_same_v<std::make_unsigned_t<long>, unsigned long>, "Unexpected result from make_unsigned for long");
        static_assert(std::is_same_v<std::make_unsigned_t<long long>, unsigned long long>, "Unexpected result from make_unsigned for long long");
        static_assert(std::is_same_v<std::make_unsigned_t<TestSignedEnum>, uint16_t>, "Unexpected result from make_unsigned for signed enum");

        ///////////////////////////////////////////////////////////////////////
        // std::remove_reference
        ///////////////////////////////////////////////////////////////////////

        static_assert(std::is_same_v<std::remove_reference_t<int*>, int*>, "Unexpected result from remove_reference with non-reference type");
        static_assert(std::is_same_v<std::remove_reference_t<int&>, int>, "Unexpected result from remove_reference with lvalue reference type");
        static_assert(std::is_same_v<std::remove_reference_t<int&&>, int>, "Unexpected result from remove_reference with rvalue reference type");

        ///////////////////////////////////////////////////////////////////////
        // std::add_lvalue_reference
        ///////////////////////////////////////////////////////////////////////

        static_assert(std::is_same_v<std::add_lvalue_reference_t<int>, int&>, "Unexpected result from add_lvalue_reference with non-reference type");
        static_assert(std::is_same_v<std::add_lvalue_reference_t<int&>, int&>, "Unexpected result from add_lvalue_reference with reference type");
        static_assert(std::is_same_v<std::add_lvalue_reference_t<int&&>, int&>, "Unexpected result from add_lvalue_reference with r-value reference type");
        static_assert(std::is_same_v<std::add_lvalue_reference_t<void>, void>, "Unexpected result from add_lvalue_reference with void type");

        ///////////////////////////////////////////////////////////////////////
        // std::add_rvalue_reference
        ///////////////////////////////////////////////////////////////////////

        static_assert(std::is_same_v<std::add_rvalue_reference_t<int>, int&&>, "Unexpected result from add_rvalue_reference with non-reference type");
        static_assert(std::is_same_v<std::add_rvalue_reference_t<int&>, int&>, "Unexpected result from add_rvalue_reference with reference type");
        static_assert(std::is_same_v<std::add_rvalue_reference_t<int&&>, int&&>, "Unexpected result from add_rvalue_reference with r-value reference type");
        static_assert(std::is_same_v<std::add_rvalue_reference_t<void>, void>, "Unexpected result from add_rvalue_reference with void type");

        ///////////////////////////////////////////////////////////////////////
        // std::remove_extent
        ///////////////////////////////////////////////////////////////////////

        // NOLINTBEGIN(cppcoreguidelines-avoid-c-arrays,hicpp-avoid-c-arrays,modernize-avoid-c-arrays)
        static_assert(std::is_same_v<std::remove_extent_t<int*>, int*>, "Unexpected result from remove_extent with non-array type");
        static_assert(std::is_same_v<std::remove_extent_t<int[]>, int>, "Unexpected result from remove_extent with array type");
        static_assert(std::is_same_v<std::remove_extent_t<int[10]>, int>, "Unexpected result from remove_extent with sized array type");
        // NOLINTEND(cppcoreguidelines-avoid-c-arrays,hicpp-avoid-c-arrays,modernize-avoid-c-arrays)

        ///////////////////////////////////////////////////////////////////////
        // std::extent
        ///////////////////////////////////////////////////////////////////////

        // NOLINTBEGIN(cppcoreguidelines-avoid-c-arrays,hicpp-avoid-c-arrays,modernize-avoid-c-arrays)
        static_assert(std::extent_v<int> == 0, "Unexpected result from extent with non-array");
        static_assert(std::extent_v<int*> == 0, "Unexpected result from extent with pointer");
        static_assert(std::extent_v<int[]> == 0, "Unexpected result from extent with unbounded array");
        static_assert(std::extent_v<int[10]> == 10, "Unexpected result from extent with bounded array");
        static_assert(std::extent_v<int[][10]> == 0, "Unexpected result from extent with bounded array");
        static_assert(std::extent_v<int[][10], 1> == 10, "Unexpected result from extent with bounded array");
        static_assert(std::extent_v<int[11][10][9], 0> == 11, "Unexpected result from extent with bounded array");
        static_assert(std::extent_v<int[11][10][9], 1> == 10, "Unexpected result from extent with bounded array");
        static_assert(std::extent_v<int[11][10][9], 2> == 9, "Unexpected result from extent with bounded array");
        // NOLINTEND(cppcoreguidelines-avoid-c-arrays,hicpp-avoid-c-arrays,modernize-avoid-c-arrays)

        ///////////////////////////////////////////////////////////////////////
        // std::remove_cv
        ///////////////////////////////////////////////////////////////////////

        static_assert(std::is_same_v<std::remove_cv_t<int>, int>, "Unexpected result from remove_cv with non-const, non-volatile type");
        static_assert(std::is_same_v<std::remove_cv_t<const int>, int>, "Unexpected result from remove_cv with const, non-volatile type");
        static_assert(std::is_same_v<std::remove_cv_t<volatile int>, int>, "Unexpected result from remove_cv with non-const, volatile type");
        static_assert(std::is_same_v<std::remove_cv_t<const volatile int>, int>, "Unexpected result from remove_cv with const, volatile type");

        ///////////////////////////////////////////////////////////////////////
        // std::add_pointer
        ///////////////////////////////////////////////////////////////////////

        static_assert(std::is_same_v<std::add_pointer_t<int>, int*>, "Unexpected result from add_pointer with base type");
        static_assert(std::is_same_v<std::add_pointer_t<int*>, int**>, "Unexpected result from add_pointer with pointer type");
        static_assert(std::is_same_v<std::add_pointer_t<int&>, int*>, "Unexpected result from add_pointer with reference type");
        static_assert(std::is_same_v<std::add_pointer_t<int(int)>, int(*)(int)>, "Unexpected result from add_pointer with function type");
        static_assert(std::is_same_v<std::add_pointer_t<int(int) const>, int(int) const>, "Unexpected result from add_pointer with cv-qualified function type");

        ///////////////////////////////////////////////////////////////////////
        // std::conditional
        ///////////////////////////////////////////////////////////////////////

        static_assert(std::is_same_v<std::conditional_t<true, int32_t, int8_t>, int32_t>, "Unexpected result from true conditional");
        static_assert(std::is_same_v<std::conditional_t<false, int32_t, int8_t>, int8_t>, "Unexpected result from false conditional");

        ///////////////////////////////////////////////////////////////////////
        // std::decay
        ///////////////////////////////////////////////////////////////////////

        static_assert(std::is_same_v<std::decay_t<int>, int>, "Unexpected result from std::decay for base type");
        static_assert(std::is_same_v<std::decay_t<int&>, int>, "Unexpected result from std::decay for lvalue ref type");
        static_assert(std::is_same_v<std::decay_t<int&&>, int>, "Unexpected result from std::decay for rvalue ref type");
        static_assert(std::is_same_v<std::decay_t<const int&>, int>, "Unexpected result from std::decay for const lvalue ref type");
        // NOLINTNEXTLINE(cppcoreguidelines-avoid-c-arrays,hicpp-avoid-c-arrays,modernize-avoid-c-arrays)
        static_assert(std::is_same_v<std::decay_t<int[2]>, int*>, "Unexpected result from std::decay for array type");
        static_assert(std::is_same_v<std::decay_t<int(int)>, int(*)(int)>, "Unexpected result from std::decay for function type");

        ///////////////////////////////////////////////////////////////////////
        // std::enable_if
        ///////////////////////////////////////////////////////////////////////

        // #TODO: Update the following to requires

        template<class T>
        constexpr typename std::enable_if_t<std::is_reference_v<T>, bool> TestEnableIf() { return true; } // NOLINT(modernize-use-constraints)
        template<class T>
        constexpr typename std::enable_if_t<!std::is_reference_v<T>, bool> TestEnableIf() { return false; } // NOLINT(modernize-use-constraints)

        static_assert(!TestEnableIf<int>(), "Unexpected result from enable_if");
        static_assert(TestEnableIf<int&>(), "Unexpected result from enable_if");

        ///////////////////////////////////////////////////////////////////////
        // std::void_t
        ///////////////////////////////////////////////////////////////////////

        static_assert(std::is_same_v<std::void_t<int>, void>, "Unexpected result from void_t");
        static_assert(std::is_same_v<std::void_t<int, float, bool>, void>, "Unexpected result from void_t");
    }
}
// NOLINTEND(cppcoreguidelines-avoid-magic-numbers,readability-magic-numbers)