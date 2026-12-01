#include "postfix_form.h"
#include "stack.h"
#include <string>
#include <iostream>
#include <limits>
#include <sstream>
#include <cctype>

bool TPostfixExpression::valid_operand(char c, const std::string& buffer) const {
	if (buffer.empty() && (isalpha(c) || isdigit(c))) return true;
	else if (!buffer.empty() && isalpha(buffer[0]) && (isalpha(c) || isdigit(c) || c == '_')) return true;
	else if (!buffer.empty() && isdigit(buffer[0]) && (isdigit(c) || (c == '.' && buffer.find('.') == std::string::npos))) return true;

	return false;
}

int TPostfixExpression::GetPriority(const Token* op) const {
	switch (op->token[0]) {
	case '*': return 3;
	case '/': return 3;
	case '+': return 2;
	case '-': return 2;
	case ')': return 1;
	default: return 0;
	}
}

void TPostfixExpression::Tokenizer(const std::string& expr) {
	std::vector<Token*> res;

	std::string operand_buf = "";
	bool unar_minus = false;
	for (int i = 0; i < expr.size(); i++) {
		char c = expr[i];

		if (operand_buf.empty() && c == '-') {
			int j = i - 1;
			while (j >= 0 && expr[j] == ' ') j--;

			if (j < 0 || expr[j] == '(') {
				unar_minus = true;
				continue;
			}
		}

		if (valid_operand(c, operand_buf)) {
			operand_buf += c;
		}
		else {
			if (!operand_buf.empty()) {
				if (isdigit(operand_buf[0])) {
					if (unar_minus)operand_buf = "-" + operand_buf;
					res.push_back(new ConstToken(CONST, operand_buf, std::stod(operand_buf)));
				}
				else {
					if (unar_minus)res.push_back(new OperationToken(OPERATION, "u-"));
					res.push_back(new VariableToken(VARIABLE, operand_buf));
				}
				operand_buf.clear();
				unar_minus = false;
			}

			if (c == ' ') continue;
			else if (c == '(') res.push_back(new BRToken(OPENBR, c));
			else if (c == ')') res.push_back(new BRToken(CLOSEBR, c));
			else if (c == '+' || c == '-' || c == '*' || c == '/') {
				res.push_back(new OperationToken(OPERATION, c));
			}
			else {
				throw std::runtime_error("Unknown symbol");
			}
		}
	}
	if (!operand_buf.empty()) {
		if (isdigit(operand_buf[0])) {
			if (unar_minus)operand_buf = "-" + operand_buf;
			res.push_back(new ConstToken(CONST, operand_buf, std::stod(operand_buf)));
		}
		else {
			if (unar_minus)res.push_back(new OperationToken(OPERATION, "u-"));
			res.push_back(new VariableToken(VARIABLE, operand_buf));
		}
		operand_buf.clear();
		unar_minus = false;
	}

	this->tokens = res;
	res.clear();
}


TPostfixExpression::TPostfixExpression(const std::string& expr) : infixExpr(expr) {
	Tokenizer(expr);
	TStack<Token*> TStack1(expr.size() + 1);
	TStack<Token*> TStack2(expr.size() + 1);
	int balance = 0;

	for (int i = 0; i < tokens.size(); i++) {
		auto token = tokens[i];

		if (token->token == "u-") {
			TStack1.push(token);
			continue;
		}

		if (token->type == VARIABLE || token->type == CONST) {
			TStack1.push(token);
		}
		else if (token->type == OPENBR) {
			TStack2.push(token); balance++;
		}
		else if (token->type == CLOSEBR) {
			balance--;
			if (balance < 0) {
				throw std::runtime_error("The balance of the parentheses is disrupted");
			}

			while (!TStack2.isEmpty() && TStack2.Top()->type != OPENBR) {
				TStack1.push(TStack2.Top());
				TStack2.pop();
			}
			TStack2.pop();
		}
		else if (token->type == OPERATION) {
			while (!TStack2.isEmpty() && TStack2.Top()->type != OPENBR &&
				GetPriority(TStack2.Top()) >= GetPriority(token)) {
				TStack1.push(TStack2.Top());
				TStack2.pop();
			}
			TStack2.push(token);
		}
	}

	if (balance != 0) {
		throw std::runtime_error("The balance of the parentheses is disrupted");
	}

	while (!TStack2.isEmpty()) {
		TStack1.push(TStack2.Top());
		TStack2.pop();
	}

	while (!TStack1.isEmpty()) {
		postfixExpr = TStack1.Top()->token + " " + postfixExpr;
		TStack1.pop();
	}
}

TPostfixExpression::~TPostfixExpression() {
	for (Token* token : tokens) {
		delete token;
	}
	tokens.clear();
}

double TPostfixExpression::ReadValue(const std::string& name) const {
	while (true) {
		std::cout << "Enter the value for the operand " << name << ": ";
		std::string line;
		std::getline(std::cin, line);
		std::istringstream iss(line);
		double val; char extra;
		if ((iss >> val) && !(iss >> extra))
			return val;
		std::cout << "\nEnter the correct value.\n";
	}
}

void TPostfixExpression::SetOperandValue(std::vector<Token*>& operands) const {
	for (Token* token : tokens) {
		if (!(token->type == VARIABLE || token->type == CONST)) continue;

		bool flag_dublicate = false;
		for (Token* target : operands) {
			if (target->token == token->token) { flag_dublicate = true; break; }
		}
		if (flag_dublicate) continue;

		if (token->type == VARIABLE) {
			operands.push_back(new VariableToken(token->type, token->token, ReadValue(token->token)));
		}
		else {
			operands.push_back(new ConstToken(token->type, token->token, token->GetValue()));
		}
	}
}

double TPostfixExpression::Calculate(const std::vector<Token*>& operands) const {
	if (postfixExpr.empty()) throw std::runtime_error("The expression is empty.");

	TStack<double> st(postfixExpr.size() + 1);
	std::stringstream ss(postfixExpr);
	std::string token_in_postfix;

	bool unar_minus = false;
	while (ss >> token_in_postfix) {
		if (token_in_postfix == "u-") {
			unar_minus = true;
			continue;
		}

		if (isalpha(token_in_postfix[0])) {
			double val = 0.0;
			bool found = false;

			for (Token* operand : operands) {
				if (operand->token == token_in_postfix) {
					val = (unar_minus) ? operand->GetValue() * (-1) : operand->GetValue();
					found = true;
					break;
				}
			}

			if (!found) throw std::runtime_error("The operand does not matter");
			unar_minus = false;
			st.push(val);
		}
		else if (token_in_postfix.size() > 1 || isdigit(token_in_postfix[0])) {
			double val = 0.0;
			bool found = false;

			for (Token* operand : operands) {
				if (operand->token == token_in_postfix) {
					val = operand->GetValue();
					found = true;
					break;
				}
			}

			if (!found) throw std::runtime_error("The operand does not matter");
			st.push(val);
		}
		else if (token_in_postfix == "+" || token_in_postfix == "-" || token_in_postfix == "*" || token_in_postfix == "/") {
			if (st.isEmpty()) throw std::runtime_error("Insufficient operands");
			double b = st.Top(); st.pop();

			if (st.isEmpty()) throw std::runtime_error("Insufficient operands");
			double a = st.Top(); st.pop();

			double res = 0;
			switch (token_in_postfix[0]) {
			case '+': res = a + b; break;
			case '-': res = a - b; break;
			case '*': res = a * b; break;
			case '/':
				if (b == 0.0) throw std::runtime_error("Division by zero");
				res = a / b;
				break;
			}
			st.push(res);
		}
	}

	if (st.isEmpty()) throw std::runtime_error("Calculation errorû");
	double result = st.Top(); st.pop();

	if (!st.isEmpty()) throw std::runtime_error("There are still some extra numbers left in the stack");

	return result;
}