#include "postfix_form.h"
#include <gtest/gtest.h>

TEST(TPostfixExpression, can_create_from_simple_expression_with_up_letters) {
    ASSERT_NO_THROW(TPostfixExpression e("A+B"));
}

TEST(TPostfixExpression, can_create_from_simple_expression_with_low_letters) {
    ASSERT_NO_THROW(TPostfixExpression e("a+b"));
}

TEST(TPostfixExpression, can_create_from_simple_expression_with_identifier) {
    ASSERT_NO_THROW(TPostfixExpression e("x1+x2"));
    ASSERT_NO_THROW(TPostfixExpression e("x_1a+x_1b"));
}

TEST(TPostfixExpression, can_create_from_simple_expression_with_constants) {
    ASSERT_NO_THROW(TPostfixExpression e("-1.2 + 5"));
    ASSERT_NO_THROW(TPostfixExpression e("1.02 + (-1.2)"));
}

TEST(TPostfixExpression, can_create_from_expression_with_negative_letters) {
    ASSERT_NO_THROW(TPostfixExpression e("-A + (-B)"));
}

TEST(TPostfixExpression, can_create_from_complex_expression) {
    ASSERT_NO_THROW(TPostfixExpression e("(-A + B) * C / 2.5"));
}



TEST(TPostfixExpression, converts_single_variable) {
    TPostfixExpression e("x1");
    ASSERT_EQ("x1 ", e.GetPostfix());
}

TEST(TPostfixExpression, converts_single_constant) {
    TPostfixExpression e("42");
    ASSERT_EQ("42 ", e.GetPostfix());
}

TEST(TPostfixExpression, converts_single_negative_constant) {
    TPostfixExpression e("-5");
    ASSERT_EQ("-5 ", e.GetPostfix());
}

TEST(TPostfixExpression, converts_addition) {
    TPostfixExpression e("x1+x2");
    ASSERT_EQ("x1 x2 + ", e.GetPostfix());
}

TEST(TPostfixExpression, converts_subtraction) {
    TPostfixExpression e("x1-x2");
    ASSERT_EQ("x1 x2 - ", e.GetPostfix());
}

TEST(TPostfixExpression, converts_multiplication) {
    TPostfixExpression e("x1*x2");
    ASSERT_EQ("x1 x2 * ", e.GetPostfix());
}

TEST(TPostfixExpression, converts_division) {
    TPostfixExpression e("x1/x2");
    ASSERT_EQ("x1 x2 / ", e.GetPostfix());
}

TEST(TPostfixExpression, converts_addition_with_unary_minus_on_variables) {
    TPostfixExpression e("-x1 + (-x2)");
    ASSERT_EQ("u- x1 u- x2 + ", e.GetPostfix());
}

TEST(TPostfixExpression, converts_unary_minus_on_single_variable) {
    TPostfixExpression e("-A");
    ASSERT_EQ("u- A ", e.GetPostfix());
}

TEST(TPostfixExpression, converts_unary_minus_on_constant_in_expression) {
    TPostfixExpression e("-5 + A");
    ASSERT_EQ("-5 A + ", e.GetPostfix());
}

TEST(TPostfixExpression, converts_multiplication_priority_over_addition) {
    TPostfixExpression e("x1+x2*x_3");
    ASSERT_EQ("x1 x2 x_3 * + ", e.GetPostfix());
}

TEST(TPostfixExpression, converts_multiplication_before_addition) {
    TPostfixExpression e("x1*x2+x_3");
    ASSERT_EQ("x1 x2 * x_3 + ", e.GetPostfix());
}

TEST(TPostfixExpression, converts_division_priority_over_subtraction) {
    TPostfixExpression e("x1-x2/x_3");
    ASSERT_EQ("x1 x2 x_3 / - ", e.GetPostfix());
}

TEST(TPostfixExpression, respects_left_associativity_for_subtraction) {
    TPostfixExpression e("x1-x2-x_3");
    ASSERT_EQ("x1 x2 - x_3 - ", e.GetPostfix());
}

TEST(TPostfixExpression, respects_left_associativity_for_division) {
    TPostfixExpression e("x1/x2/x_3");
    ASSERT_EQ("x1 x2 / x_3 / ", e.GetPostfix());
}

TEST(TPostfixExpression, respects_parentheses) {
    TPostfixExpression e("(x1+x2)*x_3");
    ASSERT_EQ("x1 x2 + x_3 * ", e.GetPostfix());
}

TEST(TPostfixExpression, respects_nested_parentheses) {
    TPostfixExpression e("((x1+x2))");
    ASSERT_EQ("x1 x2 + ", e.GetPostfix());
}

TEST(TPostfixExpression, respects_deeply_nested_parentheses) {
    TPostfixExpression e("(((A+B)))");
    ASSERT_EQ("A B + ", e.GetPostfix());
}

TEST(TPostfixExpression, respects_parentheses_with_unary_minus) {
    TPostfixExpression e("(-A + B) * C");
    ASSERT_EQ("u- A B + C * ", e.GetPostfix());
}

TEST(TPostfixExpression, ignores_leading_spaces) {
    TPostfixExpression e("  x1 + x2");
    ASSERT_EQ("x1 x2 + ", e.GetPostfix());
}

TEST(TPostfixExpression, ignores_trailing_spaces) {
    TPostfixExpression e("x1 + x2  ");
    ASSERT_EQ("x1 x2 + ", e.GetPostfix());
}

TEST(TPostfixExpression, ignores_multiple_spaces_between_tokens) {
    TPostfixExpression e("x1  +   x2");
    ASSERT_EQ("x1 x2 + ", e.GetPostfix());
}

TEST(TPostfixExpression, empty_expression_produces_empty_postfix) {
    TPostfixExpression e("");
    ASSERT_EQ("", e.GetPostfix());
}

TEST(TPostfixExpression, whitespace_only_expression_produces_empty_postfix) {
    TPostfixExpression e("   ");
    ASSERT_EQ("", e.GetPostfix());
}



TEST(TPostfixExpression, throws_on_extra_closing_bracket) {
    ASSERT_THROW(TPostfixExpression e("A+B)"), std::runtime_error);
}

TEST(TPostfixExpression, throws_on_missing_closing_bracket) {
    ASSERT_THROW(TPostfixExpression e("A+(B"), std::runtime_error);
}

TEST(TPostfixExpression, throws_on_only_opening_bracket) {
    ASSERT_THROW(TPostfixExpression e("("), std::runtime_error);
}

TEST(TPostfixExpression, throws_on_only_closing_bracket) {
    ASSERT_THROW(TPostfixExpression e(")"), std::runtime_error);
}

TEST(TPostfixExpression, throws_on_multiple_opening_brackets) {
    ASSERT_THROW(TPostfixExpression e("((A"), std::runtime_error);
}

TEST(TPostfixExpression, throws_on_multiple_closing_brackets) {
    ASSERT_THROW(TPostfixExpression e("A))"), std::runtime_error);
}

TEST(TPostfixExpression, throws_on_invalid_constant_with_two_dots) {
    ASSERT_THROW(TPostfixExpression e("1.7.3"), std::runtime_error);
}

TEST(TPostfixExpression, throws_on_special_character_dollar) {
    ASSERT_THROW(TPostfixExpression e("A$B"), std::runtime_error);
}

TEST(TPostfixExpression, throws_on_special_character_at) {
    ASSERT_THROW(TPostfixExpression e("A@B"), std::runtime_error);
}

TEST(TPostfixExpression, throws_on_special_character_exclamation) {
    ASSERT_THROW(TPostfixExpression e("A!B"), std::runtime_error);
}

TEST(TPostfixExpression, throws_on_unknown_operator) {
    ASSERT_THROW(TPostfixExpression e("A^B"), std::runtime_error);
}

TEST(TPostfixExpression, throws_on_expression_starting_with_operator) {
    ASSERT_THROW(TPostfixExpression e("*A"), std::runtime_error);
}

TEST(TPostfixExpression, throws_on_expression_ending_with_operator) {
    ASSERT_THROW(TPostfixExpression e("A+"), std::runtime_error);
}

TEST(TPostfixExpression, throws_on_consecutive_operators) {
    ASSERT_THROW(TPostfixExpression e("A++B"), std::runtime_error);
}



TEST(TPostfixExpression, calculate_addition) {
    TPostfixExpression e("A+B");
    std::vector<Token*> ops;
    ops.push_back(new VariableToken(VARIABLE, "A", 2.0));
    ops.push_back(new VariableToken(VARIABLE, "B", 3.0));
    ASSERT_DOUBLE_EQ(5.0, e.Calculate(ops));
    for (auto* t : ops) delete t;
}

TEST(TPostfixExpression, calculate_addition_with_negative_letters) {
    TPostfixExpression e("-A + (-B)");
    std::vector<Token*> ops;
    ops.push_back(new VariableToken(VARIABLE, "A", 2.0));
    ops.push_back(new VariableToken(VARIABLE, "B", 3.0));
    ASSERT_DOUBLE_EQ(-5.0, e.Calculate(ops));
    for (auto* t : ops) delete t;
}

TEST(TPostfixExpression, calculate_subtraction) {
    TPostfixExpression e("A-B");
    std::vector<Token*> ops;
    ops.push_back(new VariableToken(VARIABLE, "A", 2.0));
    ops.push_back(new VariableToken(VARIABLE, "B", 3.0));
    ASSERT_DOUBLE_EQ(-1.0, e.Calculate(ops));
    for (auto* t : ops) delete t;
}

TEST(TPostfixExpression, calculate_multiplication) {
    TPostfixExpression e("A*B");
    std::vector<Token*> ops;
    ops.push_back(new VariableToken(VARIABLE, "A", 2.0));
    ops.push_back(new VariableToken(VARIABLE, "B", 3.0));
    ASSERT_DOUBLE_EQ(6.0, e.Calculate(ops));
    for (auto* t : ops) delete t;
}

TEST(TPostfixExpression, calculate_division) {
    TPostfixExpression e("A/B");
    std::vector<Token*> ops;
    ops.push_back(new VariableToken(VARIABLE, "A", 6.0));
    ops.push_back(new VariableToken(VARIABLE, "B", 3.0));
    ASSERT_DOUBLE_EQ(2.0, e.Calculate(ops));
    for (auto* t : ops) delete t;
}

TEST(TPostfixExpression, calculate_single_operand) {
    TPostfixExpression e("A");
    std::vector<Token*> ops;
    ops.push_back(new VariableToken(VARIABLE, "A", 42.0));
    ASSERT_DOUBLE_EQ(42.0, e.Calculate(ops));
    for (auto* t : ops) delete t;
}

TEST(TPostfixExpression, calculate_respects_priority) {
    TPostfixExpression e("A+B*C");
    std::vector<Token*> ops;
    ops.push_back(new VariableToken(VARIABLE, "A", 1.0));
    ops.push_back(new VariableToken(VARIABLE, "B", 2.0));
    ops.push_back(new VariableToken(VARIABLE, "C", 3.0));
    ASSERT_DOUBLE_EQ(7.0, e.Calculate(ops));
    for (auto* t : ops) delete t;
}

TEST(TPostfixExpression, calculate_respects_parentheses) {
    TPostfixExpression e("(A+B)*C");
    std::vector<Token*> ops;
    ops.push_back(new VariableToken(VARIABLE, "A", 1.0));
    ops.push_back(new VariableToken(VARIABLE, "B", 2.0));
    ops.push_back(new VariableToken(VARIABLE, "C", 3.0));
    ASSERT_DOUBLE_EQ(9.0, e.Calculate(ops));
    for (auto* t : ops) delete t;
}



TEST(TPostfixExpression, calculate_with_only_constants) {
    TPostfixExpression e("5+3");
    std::vector<Token*> ops;
    ops.push_back(new ConstToken(CONST, "5", 5.0));
    ops.push_back(new ConstToken(CONST, "3", 3.0));
    ASSERT_DOUBLE_EQ(8.0, e.Calculate(ops));
    for (auto* t : ops) delete t;
}

TEST(TPostfixExpression, calculate_with_negative_constants) {
    TPostfixExpression e("-5 + -3");
    std::vector<Token*> ops;
    ops.push_back(new ConstToken(CONST, "-5", -5.0));
    ops.push_back(new ConstToken(CONST, "-3", -3.0));
    ASSERT_DOUBLE_EQ(-8.0, e.Calculate(ops));
    for (auto* t : ops) delete t;
}

TEST(TPostfixExpression, calculate_with_decimal_constants) {
    TPostfixExpression e("1.5 * 2.0");
    std::vector<Token*> ops;
    ops.push_back(new ConstToken(CONST, "1.5", 1.5));
    ops.push_back(new ConstToken(CONST, "2.0", 2.0));
    ASSERT_DOUBLE_EQ(3.0, e.Calculate(ops));
    for (auto* t : ops) delete t;
}

TEST(TPostfixExpression, calculate_with_single_negative_constant) {
    TPostfixExpression e("-5");
    std::vector<Token*> ops;
    ops.push_back(new ConstToken(CONST, "-5", -5.0));
    ASSERT_DOUBLE_EQ(-5.0, e.Calculate(ops));
    for (auto* t : ops) delete t;
}



TEST(TPostfixExpression, calculate_with_unary_minus_on_variable) {
    TPostfixExpression e("-A");
    std::vector<Token*> ops;
    ops.push_back(new VariableToken(VARIABLE, "A", 5.0));
    ASSERT_DOUBLE_EQ(-5.0, e.Calculate(ops));
    for (auto* t : ops) delete t;
}

TEST(TPostfixExpression, calculate_with_unary_minus_on_constant) {
    TPostfixExpression e("-5");
    std::vector<Token*> ops;
    ops.push_back(new ConstToken(CONST, "-5", -5.0));
    ASSERT_DOUBLE_EQ(-5.0, e.Calculate(ops));
    for (auto* t : ops) delete t;
}

TEST(TPostfixExpression, calculate_with_double_unary_minus) {
    TPostfixExpression e("-(-A)");
    std::vector<Token*> ops;
    ops.push_back(new VariableToken(VARIABLE, "A", 5.0));
    ASSERT_DOUBLE_EQ(5.0, e.Calculate(ops));
    for (auto* t : ops) delete t;
}

TEST(TPostfixExpression, calculate_with_unary_minus_in_expression) {
    TPostfixExpression e("-A + B");
    std::vector<Token*> ops;
    ops.push_back(new VariableToken(VARIABLE, "A", 3.0));
    ops.push_back(new VariableToken(VARIABLE, "B", 7.0));
    ASSERT_DOUBLE_EQ(4.0, e.Calculate(ops));
    for (auto* t : ops) delete t;
}

TEST(TPostfixExpression, calculate_multiple_unary_minuses) {
    TPostfixExpression e("-A + -B");
    std::vector<Token*> ops;
    ops.push_back(new VariableToken(VARIABLE, "A", 2.0));
    ops.push_back(new VariableToken(VARIABLE, "B", 3.0));
    ASSERT_DOUBLE_EQ(-5.0, e.Calculate(ops));
    for (auto* t : ops) delete t;
}

TEST(TPostfixExpression, calculate_unary_minus_with_division) {
    TPostfixExpression e("-A / B");
    std::vector<Token*> ops;
    ops.push_back(new VariableToken(VARIABLE, "A", 10.0));
    ops.push_back(new VariableToken(VARIABLE, "B", 2.0));
    ASSERT_DOUBLE_EQ(-5.0, e.Calculate(ops));
    for (auto* t : ops) delete t;
}

TEST(TPostfixExpression, calculate_with_parentheses_and_unary_minus) {
    TPostfixExpression e("(-A + B) * C");
    std::vector<Token*> ops;
    ops.push_back(new VariableToken(VARIABLE, "A", 5.0));
    ops.push_back(new VariableToken(VARIABLE, "B", 8.0));
    ops.push_back(new VariableToken(VARIABLE, "C", 2.0));
    ASSERT_DOUBLE_EQ(6.0, e.Calculate(ops));
    for (auto* t : ops) delete t;
}




TEST(TPostfixExpression, calculate_with_mixed_variables_and_constants) {
    TPostfixExpression e("A + 5 * B");
    std::vector<Token*> ops;
    ops.push_back(new VariableToken(VARIABLE, "A", 2.0));
    ops.push_back(new ConstToken(CONST, "5", 5.0));
    ops.push_back(new VariableToken(VARIABLE, "B", 3.0));
    ASSERT_DOUBLE_EQ(17.0, e.Calculate(ops));
    for (auto* t : ops) delete t;
}

TEST(TPostfixExpression, calculate_with_unary_minus_and_constants) {
    TPostfixExpression e("-A + 5");
    std::vector<Token*> ops;
    ops.push_back(new VariableToken(VARIABLE, "A", 3.0));
    ops.push_back(new ConstToken(CONST, "5", 5.0));
    ASSERT_DOUBLE_EQ(2.0, e.Calculate(ops));
    for (auto* t : ops) delete t;
}

TEST(TPostfixExpression, calculate_with_unary_minus_on_constant_in_expression) {
    TPostfixExpression e("-5 + A");
    std::vector<Token*> ops;
    ops.push_back(new ConstToken(CONST, "-5", -5.0));
    ops.push_back(new VariableToken(VARIABLE, "A", 10.0));
    ASSERT_DOUBLE_EQ(5.0, e.Calculate(ops));
    for (auto* t : ops) delete t;
}

TEST(TPostfixExpression, calculate_complex_mixed_expression) {
    TPostfixExpression e("-A * B + 5 - C");
    std::vector<Token*> ops;
    ops.push_back(new VariableToken(VARIABLE, "A", 2.0));
    ops.push_back(new VariableToken(VARIABLE, "B", 3.0));
    ops.push_back(new ConstToken(CONST, "5", 5.0));
    ops.push_back(new VariableToken(VARIABLE, "C", 1.0));
    ASSERT_DOUBLE_EQ(-2.0, e.Calculate(ops));
    for (auto* t : ops) delete t;
}

TEST(TPostfixExpression, calculate_with_negative_constant_and_variable) {
    TPostfixExpression e("-5 * A");
    std::vector<Token*> ops;
    ops.push_back(new ConstToken(CONST, "-5", -5.0));
    ops.push_back(new VariableToken(VARIABLE, "A", 3.0));
    ASSERT_DOUBLE_EQ(-15.0, e.Calculate(ops));
    for (auto* t : ops) delete t;
}

TEST(TPostfixExpression, calculate_constant_division_by_variable) {
    TPostfixExpression e("10 / A");
    std::vector<Token*> ops;
    ops.push_back(new ConstToken(CONST, "10", 10.0));
    ops.push_back(new VariableToken(VARIABLE, "A", 2.0));
    ASSERT_DOUBLE_EQ(5.0, e.Calculate(ops));
    for (auto* t : ops) delete t;
}

TEST(TPostfixExpression, calculate_variable_division_by_constant) {
    TPostfixExpression e("A / 2");
    std::vector<Token*> ops;
    ops.push_back(new VariableToken(VARIABLE, "A", 10.0));
    ops.push_back(new ConstToken(CONST, "2", 2.0));
    ASSERT_DOUBLE_EQ(5.0, e.Calculate(ops));
    for (auto* t : ops) delete t;
}

TEST(TPostfixExpression, calculate_with_constants) {
    TPostfixExpression e("A+5");
    std::vector<Token*> ops;
    ops.push_back(new VariableToken(VARIABLE, "A", 2.0));
    ops.push_back(new ConstToken(CONST, "5", 5.0));
    ASSERT_DOUBLE_EQ(7.0, e.Calculate(ops));
    for (auto* t : ops) delete t;
}



TEST(TPostfixExpression, calculate_throws_on_empty_expression) {
    TPostfixExpression e("");
    std::vector<Token*> ops;
    ASSERT_THROW(e.Calculate(ops), std::runtime_error);
}

TEST(TPostfixExpression, calculate_throws_on_division_by_zero) {
    TPostfixExpression e("A/B");
    std::vector<Token*> ops;
    ops.push_back(new VariableToken(VARIABLE, "A", 1.0));
    ops.push_back(new VariableToken(VARIABLE, "B", 0.0));
    ASSERT_THROW(e.Calculate(ops), std::runtime_error);
    for (auto* t : ops) delete t;
}

TEST(TPostfixExpression, calculate_throws_when_operand_not_found) {
    TPostfixExpression e("A+B");
    std::vector<Token*> ops;
    ops.push_back(new VariableToken(VARIABLE, "A", 1.0));
    // B отсутствует
    ASSERT_THROW(e.Calculate(ops), std::runtime_error);
    for (auto* t : ops) delete t;
}

TEST(TPostfixExpression, calculate_throws_on_division_by_zero_with_constant) {
    TPostfixExpression e("A/0");
    std::vector<Token*> ops;
    ops.push_back(new VariableToken(VARIABLE, "A", 1.0));
    ops.push_back(new ConstToken(CONST, "0", 0.0));
    ASSERT_THROW(e.Calculate(ops), std::runtime_error);
    for (auto* t : ops) delete t;
}