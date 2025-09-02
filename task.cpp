#include <iostream>
#include <type_traits>
#include <vector>

using namespace std;

template <typename T>
T increment (T x)
{
    static_assert(is_integral_v<T>);
    return x+1;
}

template <typename T>
typename enable_if<is_floating_point<T>::value>::type describe (T)
{
    cout << "floating point" << endl;
}

template <typename T>
typename enable_if<is_integral<T>::value>::type describe(T)
{
    cout << "integral" << endl;
}

template <typename T>
void print_ptr (T x)
{
    static_assert(is_pointer_v<T>);
}

template <typename T>
struct has_size
{
private:
    template<typename U>
    static auto test(int) -> decltype(declval<const U&>().size(), true_type{});

    template <typename>
    static false_type test (...);

public:
    using type = decltype(test<T>(0));
    static constexpr bool value = type::value;
};

int main()
{
    static_assert(has_size<std::vector<int>>::value);
    static_assert(!has_size<int>::value);
    static_assert(is_same<has_size<std::vector<int>>::type, std::true_type>::value);
    static_assert(is_same<has_size<int>::type, std::false_type>::value);

    cout << has_size<int>::value << endl;
    cout << has_size<vector<int>>::value << endl;
    cout << is_same<has_size<vector<int>>::type, true_type>::value << endl;
    cout << is_same<has_size<int>::type, std::false_type>::value << endl;
}
