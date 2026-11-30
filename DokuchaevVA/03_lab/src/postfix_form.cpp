#include "postfix_form.h"
#include <iostream>
#include "stack.h"
#include "postfix_form.h"
#define MAXSIZE 100

int postfix_form::priority(char symbol) {
	if ((symbol == '*') || (symbol == '/')) return 3;
	if ((symbol == '+') || (symbol == '-')) return 2;
	if ((symbol == '(')) return 1;
	if ((symbol == '=')) return 0;
	return -1;

}
postfix_form::postfix_form(const std::string& str) : infix(str), postfix(infix.size()) {
	bool expOperand = true;
	int balanse = 0;
	bool foundEq = false;
	stack<char> stack1(MAXSIZE);
	stack<char> stack2(MAXSIZE);

	for (char symbol : infix) {
		if ((symbol >= 'A') && (symbol <= 'Z') && (expOperand == true) && (foundEq == 0)) {
			stack1.push(symbol);
			entered[symbol - 'A']++;
			expOperand = false;
		}

		else if (((symbol == '-') || (symbol == '+') || (symbol == '*') || (symbol == '/')) && (expOperand == false) && (foundEq == 0)) {
			if (stack2.isEmpty() == 0) {
				if (priority(symbol) > priority(stack2.top())) stack2.push(symbol);
				else {
					while ((stack2.isEmpty() == 0) && (priority(symbol) <= priority(stack2.top()))) {
						stack1.push(stack2.top());
						stack2.pop();
					}
					stack2.push(symbol);
				}
			}
			else stack2.push(symbol);
			expOperand = true;
		}
		else if (symbol == '(') {
			stack2.push(symbol);
			balanse++;
		}

		else if (symbol == ')') {
			while (stack2.top() != '(') {
				stack1.push(stack2.top());
				stack2.pop();
			}
			stack2.pop();
			balanse--;
			expOperand = false;
		}

		else if ((symbol == '=') && (expOperand == 0) && (foundEq == 0) && (balanse == 0)) {
			foundEq = 1;
			while (stack2.isEmpty() == 0) {
				stack1.push(stack2.top());
				stack2.pop();
			}
		}

		else
		{
			throw std::exception("wrong infix form");
		}
	}
	if (foundEq == 0 || balanse>0) throw std::exception("wrong infix form");
	while (stack1.isEmpty() == 0) {
		postfix.push(stack1.top());
		stack1.pop();
	}
}
void postfix_form::inputValues() {
	int i = 0;
	while (i != 26) {
		if (entered[i] == true) {
			std::cout << "\nPlease write: " << char('A'+i)<<"\n";
			std::cin >> alphabet[i];
		}
		i++;
	}
	std::cout << '\n';
}
void postfix_form::getPostfix() {
	stack<char> tmp1(postfix);

	while (tmp1.isEmpty() == 0) {
		std::cout << tmp1.top();
		tmp1.pop();
	}
}
double postfix_form::calculate() { 
	stack<double> tmp(postfix.stract_size());
	stack<char> tmp2(postfix);

	while (tmp2.isEmpty() == 0) {
		if (tmp2.top() >= 'A' && tmp2.top() <= 'Z') {
			tmp.push(alphabet[tmp2.top() - 'A']);
			tmp2.pop();
		}
		else if (tmp2.top() == '+' || tmp2.top() == '-'|| tmp2.top() == '*' || tmp2.top() == '/') {
			char sign = tmp2.top();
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
				tmp.push(sletter / fletter);
			}
		}
	}
	return tmp.top();
} //считаем




// переводим строку в постфиксную форму
