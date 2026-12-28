#include <gtest.h>
#include <sstream>
#include <stdexcept>
#include "stack.h"
#include "postfix_form.h"


TEST(postfix_test, priority_plus) {
    postfix_form tmp("A+B=");
    char symbol = '+';
    ASSERT_EQ(tmp.priority(symbol), 2);
}

TEST(postfix_test, priority_else) {
    postfix_form tmp("A+B=");
    char symbol = 'W';
    ASSERT_EQ(tmp.priority(symbol), -1);
}

TEST(postfix_test, can_apply_right_form) {
    ASSERT_NO_THROW(postfix_form tmp("A+B="));
}

TEST(postfix_test, cant_apply_incorrect_form) {
    ASSERT_ANY_THROW(postfix_form tmp("A++B="));
    ASSERT_ANY_THROW(postfix_form tmp("A B="));
    ASSERT_ANY_THROW(postfix_form tmp("A+B=="));
    ASSERT_ANY_THROW(postfix_form tmp("A=+B="));
    ASSERT_ANY_THROW(postfix_form tmp("A**B="));
    ASSERT_ANY_THROW(postfix_form tmp("A(**B="));
    ASSERT_ANY_THROW(postfix_form tmp("A)**B="));
}

TEST(postfix_test, malformed_expression) {
    ASSERT_ANY_THROW(postfix_form tmp("A+AB"));
    ASSERT_ANY_THROW(postfix_form tmp("(AB+ABC="));
    ASSERT_ANY_THROW(postfix_form tmp("AB+()="));
    ASSERT_ANY_THROW(postfix_form tmp("ABC=AB"));
    ASSERT_ANY_THROW(postfix_form tmp("AB(C)="));
}
