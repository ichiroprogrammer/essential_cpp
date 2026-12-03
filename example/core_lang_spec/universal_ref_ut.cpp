#include <type_traits>

#include "gtest_wrapper.h"

#include "suppress_warning.h"

namespace ForwardingRef {
// clang-format off
// @@@ sample begin 0:0

template <typename T>
int f(T&& t) noexcept                       // tはforwardingリファレンス     以降f-0とする
{
    IGNORE_UNUSED_VAR(t);  // @@@ delete
    return 0;
}

template <typename T>
int f(std::vector<T>&& t) noexcept          // tはrvalueリファレンス    以降f-1とする
{
    IGNORE_UNUSED_VAR(t);  // @@@ delete
    return 1;
}

template <typename T>
int f(std::vector<T> const& t) noexcept     // tはrvalueリファレンス    以降f-2とする
{
    IGNORE_UNUSED_VAR(t);  // @@@ delete
    return 2;
}
// @@@ sample end
// clang-format on

void call_template_func()
{
    // @@@ sample begin 0:1

    auto       vec  = std::vector<std::string>{"lvalue"};   // vecはlvalue
    auto const cvec = std::vector<std::string>{"clvalue"};  // cvecはconstなlvalue

    ASSERT_EQ(0, f(vec));                                 // 引数はlvalue
    ASSERT_EQ(0, f(cvec));                                // 引数はconstなlvalue
    ASSERT_EQ(1, f(std::vector<std::string>{"rvalue"}));  // 引数はrvalue   f-2ではなく、f-1が呼ばれる
    // @@@ sample end
}

namespace {
TEST(ForwardingRef, forwarding_ref)
{
    // @@@ sample begin 0:2

    // sはforwardingリファレンス
    auto value_type = [](auto&& s) noexcept {
        if (std::is_same_v<std::string&, decltype(s)>) {
            return 0;
        }
        if (std::is_same_v<std::string const&, decltype(s)>) {
            return 1;
        }
        if (std::is_same_v<std::string&&, decltype(s)>) {
            return 2;
        }
        return 3;
    };

    auto       str  = std::string{"lvalue"};
    auto const cstr = std::string{"const lvalue"};

    ASSERT_EQ(0, value_type(str));
    ASSERT_EQ(1, value_type(cstr));
    ASSERT_EQ(2, value_type(std::string{"rvalue"}));
    // @@@ sample end
}
}  // namespace
}  // namespace ForwardingRef

// このファイルのlconvの日本語判定はやたら失敗するので、わざわざ日本語文章を入れている。
// この行を入れると誤判定しなくなった。
