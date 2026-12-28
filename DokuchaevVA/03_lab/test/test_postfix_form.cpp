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

TEST(postfix_test, single_name) {
    postfix_form pf("AB=");
    stack<std::string> tokens = pf.getPostfix();
    ASSERT_EQ("AB", tokens.top());
    tokens.pop();
    ASSERT_TRUE(tokens.isEmpty());
}

TEST(postfix_test, names_and_priority) {
    postfix_form pf("A + AB * ABC =");
    stack<std::string> tokens = pf.getPostfix();
    const char* expected[] = {"A", "AB", "ABC", "*", "+"};
    for (const char* token : expected) {
        ASSERT_FALSE(tokens.isEmpty());
        ASSERT_EQ(token, tokens.top());
        tokens.pop();
    }
    ASSERT_TRUE(tokens.isEmpty());

    std::istringstream input("2 3 4");
    std::ostringstream output;
    pf.inputValues(input, output);
    ASSERT_DOUBLE_EQ(14.0, pf.calculate());
}

TEST(postfix_test, repeated_operand) {
    postfix_form pf("A+AB+ABC+A=");
    std::istringstream input("2 3 4");
    std::ostringstream output;
    pf.inputValues(input, output);
    ASSERT_DOUBLE_EQ(11.0, pf.calculate());
    ASSERT_DOUBLE_EQ(11.0, pf.calculate());
}

TEST(postfix_test, brackets_and_operand_order) {
    postfix_form pf("(ABC-AB)/A=");
    std::istringstream input("10 4 2");
    std::ostringstream output;
    pf.inputValues(input, output);
    ASSERT_DOUBLE_EQ(3.0, pf.calculate());
}

TEST(postfix_test, division_by_zero) {
    postfix_form pf("ABC/AB=");
    std::istringstream input("2 0");
    std::ostringstream output;
    pf.inputValues(input, output);
    ASSERT_THROW(pf.calculate(), std::domain_error);
}

TEST(postfix_test, invalid_input) {
    postfix_form pf("AB+C=");
    std::istringstream input("2 bad");
    std::ostringstream output;
    ASSERT_THROW(pf.inputValues(input, output), std::invalid_argument);
}

TEST(postfix_test, malformed_expression) {
    ASSERT_ANY_THROW(postfix_form tmp("A+AB"));
    ASSERT_ANY_THROW(postfix_form tmp("(AB+ABC="));
    ASSERT_ANY_THROW(postfix_form tmp("AB+()="));
    ASSERT_ANY_THROW(postfix_form tmp("ABC=AB"));
    ASSERT_ANY_THROW(postfix_form tmp("AB(C)="));
}
