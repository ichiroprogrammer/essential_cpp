#include "gtest_wrapper.h"

#include "suppress_warning.h"

namespace {

// @@@ sample begin 0:0

class Widget {
public:
    // clang-format off
    explicit Widget(std::string const& name) : name_{name}, init_by_lvale_{true} {}  // lvalueによるコンストラクタ
    explicit Widget(std::string&& name) : name_{std::move(name)}, init_by_lvale_{false} {}  // rvalueによるコンストラクタ
    // clang-format on
    std::string const& GetName() const { return name_; }

    // Widget(std::string const& name)で初期化されていばtrueを返す
    bool init_by_lvale() const noexcept { return init_by_lvale_; }

private:
    std::string name_;  // コンストラクタの引数をcopy/move構築
    bool const  init_by_lvale_;
};

template <typename T>
Widget make_Widget(T&& str)
{                                         // strはforwardingリファレンス
    return Widget(std::forward<T>(str));  // perfect forwarding
}
// @@@ sample end

TEST(PerfectForwarding, forwarding)
{
    // clang-format off
    // @@@ sample begin 0:1

    std::string       str{"lvalue ref"};
    std::string const cstr{"lvalue const ref"};

    Widget w0 = make_Widget(str);               // make_Widget -> Widget(std::string const&)
    ASSERT_EQ(w0.GetName(), str);
    ASSERT_TRUE(w0.init_by_lvale());            // w0はlvalueにより初期化された

    Widget w1 = make_Widget(cstr);              // make_Widget -> Widget(std::string const&)
    ASSERT_EQ(w1.GetName(), cstr);
    ASSERT_TRUE(w1.init_by_lvale());            // w1はrvalueにより初期化された

    Widget w2 = make_Widget(std::string{"rvalue ref"});  // make_Widget -> Widget(std::string &&)
    ASSERT_EQ(w2.GetName(), "rvalue ref");
    ASSERT_FALSE(w2.init_by_lvale());           // w2はrvalueにより初期化された

    Widget w3 = make_Widget(std::move(str));    // make_Widget -> Widget(std::string &&)
    ASSERT_EQ(w3.GetName(), "lvalue ref");      // strはムーブされたのでアクセス不可
    ASSERT_FALSE(w3.init_by_lvale());           // w2はrvalueにより初期化された

    Widget w4 = make_Widget("literal");         // make_Widget -> Widget(std::string &&)
    ASSERT_EQ(w4.GetName(), "literal");         
    ASSERT_FALSE(w4.init_by_lvale());           // "literal" -> const char(&)[8] -> string&&に型推測/型変換される
                                                // w4はrvalueにより初期化された
    // @@@ sample end
    // clang-format on
}
}  // namespace
