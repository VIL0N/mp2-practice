#include "postfix_form.h"
#include <iostream>
#include <stdexcept>

int postfix_form::priority(char symbol) const{
	if ((symbol == '*') || (symbol == '/')) return 3;
	if ((symbol == '+') || (symbol == '-')) return 2;
	if ((symbol == '(')) return 1;
	if ((symbol == '=')) return 0;
	return -1;

}
postfix_form::postfix_form(const std::string& str) : infix(str), operands(MAXSIZE) {
	getPostfix();
}

bool postfix_form::contains(const std::string& name) const {
	stack<Operand> tmp(operands);
	while (!tmp.isEmpty()) {
		if (tmp.top().name == name) return true;
		tmp.pop();
	}
	return false;
}

stack<std::string> postfix_form::getPostfix() {
	bool expOperand = true;
	int balanse = 0;
	bool foundEq = false;
	stack<std::string> stack1(MAXSIZE); // операнды и операции
	stack<char> stack2(MAXSIZE); // операции

	std::size_t i = 0;
	while (i < infix.size()) {
		char symbol = infix[i];
		if (symbol == ' ' || symbol == '\t') {
			i++;
			continue;
		}
		if (foundEq) throw std::invalid_argument("wrong infix form");
		if ((symbol >= 'A') && (symbol <= 'Z') && (expOperand == true) && (foundEq == 0)) {
			std::string name;
			while (i < infix.size() && infix[i] >= 'A' && infix[i] <= 'Z') {
				name += infix[i];
				i++;
			}

			stack1.push(name);
			if (!contains(name)) operands.push(Operand{name, 0.0});
			expOperand = false;
			continue; // i уже указывает на следующий знак
		}
		else if (((symbol == '-') || (symbol == '+') || (symbol == '*') || (symbol == '/')) && (expOperand == false) && (foundEq == 0)) {
			if (stack2.isEmpty() == 0) {//не пустой
				if (priority(symbol) > priority(stack2.top())) stack2.push(symbol);
				else {
					while ((stack2.isEmpty() == 0) && (priority(symbol) <= priority(stack2.top()))) {
						stack1.push(std::string(1, stack2.top()));
						stack2.pop();
					}
					stack2.push(symbol);
				}
			}
			else stack2.push(symbol);
			expOperand = true;
		}
		else if (symbol == '(' && expOperand) {
			stack2.push(symbol);
			balanse++;
		}

		else if (symbol == ')' && !expOperand && balanse > 0) {
			while (stack2.top() != '(') {
				stack1.push(std::string(1, stack2.top()));
				stack2.pop();
			}
			stack2.pop();
			balanse--;
			expOperand = false;
		}

		else if ((symbol == '=') && (expOperand == 0) && (foundEq == 0) && (balanse == 0)) {
			foundEq = 1;
			while (stack2.isEmpty() == 0) {
				stack1.push(std::string(1, stack2.top()));
				stack2.pop();
			}
		}

		else
		{
			throw std::invalid_argument("wrong infix form");
		}
		i++;
	}

	if (foundEq == 0 || balanse>0) throw std::invalid_argument("wrong infix form");

	stack<std::string> result(MAXSIZE);
	while (!stack1.isEmpty()) {
		result.push(stack1.top());
		stack1.pop();
	}
	return result;
}
void postfix_form::inputValues(std::istream& input, std::ostream& output) {
	stack<Operand> tmp1(operands);
	stack<Operand> tmp2(MAXSIZE);

	while (!tmp1.isEmpty()) {
		tmp2.push(tmp1.top());
		tmp1.pop();
	}

	while (!tmp2.isEmpty()) {
		Operand var = tmp2.top();
		output << "\nPlease write: " << var.name << "\n";
		if (!(input >> var.value))
			throw std::invalid_argument("Expected a number");

		tmp1.push(var);
		tmp2.pop();
	}

	operands = tmp1;
	output << '\n';
}

double postfix_form::getValue(const std::string& name) const {
	stack<Operand> tmp(operands);
	while (!tmp.isEmpty()) {
		Operand var = tmp.top();
		if (var.name == name) return var.value;
		tmp.pop();
	}
	throw std::invalid_argument("Unknown variable");
}

double postfix_form::calculate() {
	stack<std::string> tmp2 = getPostfix();
	stack<double> tmp(tmp2.stract_size());

	while (tmp2.isEmpty() == 0) {
		std::string token = tmp2.top();
		if (token[0] >= 'A' && token[0] <= 'Z') {
			tmp.push(getValue(token));
			tmp2.pop();
		}
		else {
			char sign = token[0];
			double fletter = tmp.top();
			tmp.pop();
			double sletter = tmp.top();
			tmp.pop();
			tmp2.pop();

			if (sign == '+') {
				tmp.push(fletter + sletter);
			}
			else if (sign == '-') {
				tmp.push(sletter - fletter);
			}
			else if (sign == '*') {
				tmp.push(fletter * sletter);
			}
			else if (sign == '/') {
				if (fletter == 0.0) throw std::domain_error("Division by zero");
				tmp.push(sletter / fletter);
			}
		}
	}
	return tmp.top();
}
