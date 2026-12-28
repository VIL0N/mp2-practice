#include <gtest.h>
#include "stack.h"
#include "postfix_form.h"

TEST(postfix_test, priority_plus) {
    postfix_form tmp("A+B=");
    char symbol = '+';
    ASSERT_EQ(tmp.priority(symbol), 2);
}

TEST(postfix_test, can_apply_right_form) {
    ASSERT_NO_THROW(postfix_form tmp("A+B+Ñ="));
}

TEST(postfix_test, priority_else) {
    postfix_form tmp("A+B=");
    char symbol = 'W';
    ASSERT_EQ(tmp.priority(symbol), -1);
}

TEST(postfix_test, cant_apply_incorrect_form) {
    ASSERT_ANY_THROW(postfix_form tmp("-A++B="));
    ASSERT_ANY_THROW(postfix_form tmp("AB="));
    ASSERT_ANY_THROW(postfix_form tmp("A+B=="));
    ASSERT_ANY_THROW(postfix_form tmp("A=+B="));
    ASSERT_ANY_THROW(postfix_form tmp("A**B="));
    ASSERT_ANY_THROW(postfix_form tmp("A(**B="));
    ASSERT_ANY_THROW(postfix_form tmp("A)**B="));
}

//TEST(postfix_test, compute) {
//    postfix_form tmp2("A/B=");// -65/5=5
//    tmp2.inputValues();
//    int exp = 5;
//    ASSERT_EQ(tmp2.calculate(), exp);
//}

TEST(postfix_test, unary_minus) {
    EXPECT_ANY_THROW(postfix_form pf("-="));
    EXPECT_ANY_THROW(postfix_form pf("A*-="));
    EXPECT_ANY_THROW(postfix_form pf("(-)="));
    EXPECT_ANY_THROW(postfix_form pf("A-="));
}
