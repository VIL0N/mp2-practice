#include <gtest.h>
#include "stack.h"

TEST(stack_test, can_create_stack) {
    ASSERT_NO_THROW(stack<int> st(5));
}
TEST(stack_test, cant_create_stack_zero_size) {
    ASSERT_ANY_THROW(stack<int> st(0));
}
TEST(stack_test, can_assign_arr) {
    int arr[5]{ 1, 2, 3, 4, 5 };
    ASSERT_NO_THROW(stack<int> st(10, arr, 5));
}
TEST(stack_test, cant_assign_arr_with_nopositive_ind) {
    int arr[1]{ 1 };
    ASSERT_ANY_THROW(stack<int> st(10, arr, -1));
}
TEST(stack_test, cant_assign_arr_with_large_ind) {
    int arr[10]{0};
    ASSERT_ANY_THROW(stack<int> st(1, arr, 10));
}
TEST(stack_test, can_copy_stack) {
    int arr[5]{ 1, 2, 3, 4, 5 };
    stack<int> st1(5, arr, 5);
    ASSERT_NO_THROW(stack<int> st2(st1));
}

TEST(stack_test, can_check_top_stack_is_not_epmty) {
    int exp = 1;
    int arr[5]{ 5, 4, 3, 2, 1};
    stack<int> st(5, arr, 5);
    ASSERT_NO_THROW(st.top());
    ASSERT_EQ(st.top(), exp);
}
TEST(stack_test, cant_check_top_stack_is_epmty) {
    stack<int> st(5);
    ASSERT_ANY_THROW(st.top());
}

TEST(stack_test, can_push_is_not_full) {
    int exp = 6;
    int arr[5]{ 5, 4, 3, 2, 1 };
    stack<int> st(6, arr, 5);
    ASSERT_NO_THROW(st.push(exp));
    ASSERT_EQ(st.top(), exp);
}
TEST(stack_test, cant_push_is_full) {
    int exp = 1;
    int arr[5]{ 5, 4, 3, 2, 1 };
    stack<int> st(5, arr, 5);
    ASSERT_ANY_THROW(st.push(exp));
}

TEST(stack_test, can_pop_is_not_empty) {
    int arr[5]{ 5, 4, 3, 2, 1 };
    stack<int> st(5, arr, 5);
    ASSERT_NO_THROW(st.pop());
    ASSERT_EQ(st.top(), 2);
}
TEST(stack_test, cant_pop_is_empty) {
    stack<int> st(5);
    ASSERT_ANY_THROW(st.pop());
}

TEST(stack_test, is_full) {
    int arr[5]{ 5, 4, 3, 2, 1 };
    stack<int> st(5, arr, 5);
    ASSERT_TRUE(st.isFull());
}
TEST(stack_test, is_not_full) {
    int arr[5]{ 5, 4, 3, 2, 1 };
    stack<int> st(6, arr, 5);
    ASSERT_FALSE(st.isFull());
}
TEST(stack_test, is_empty) {
    stack<int> st(5);
    ASSERT_TRUE(st.isEmpty());
}
TEST(stack_test, is_not_empty) {
    int arr[5]{ 5, 4, 3, 2, 1 };
    stack<int> st(5, arr, 5);
    ASSERT_FALSE(st.isEmpty());
}
TEST(stack_test, copy_assign_elems) {
    int arr[3]{ 1, 2, 3 };
    stack<int> exp(3, arr, 3);
    stack<int> st(3);
    st = exp;
    ASSERT_EQ(st, exp);
}
TEST(stack_test, self_copy) {
    int arr[3]{ 1, 2, 3 };
    stack<int> exp(3, arr, 3);
    exp = exp;
    ASSERT_EQ(exp.top(), 3);
}
TEST(stack_test, size_of_struct) {
    stack<int> st(3);
    int exp = 3;
    ASSERT_EQ(st.stract_size(), exp);
}
TEST(stack_test, compare_struct_NE) {
    int arr[3]{ 1, 2, 3 };
    stack<int> st1(3, arr, 3);
    stack<int> st2(3, arr, 3);
    ASSERT_TRUE(st1 == st2);
}



