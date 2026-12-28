#include "postfix_form.h"
#include <iostream>
#include "stack.h"
#include "postfix_form.h"
#define MAXSIZE 100

int postfix_form::priority(char symbol) const{
	if (symbol == '~') return 4;
	if ((symbol == '*') || (symbol == '/')) return 3;
	if ((symbol == '+') || (symbol == '-')) return 2;
	if ((symbol == '(')) return 1;
	if ((symbol == '=')) return 0;
	return -1;

}
postfix_form::postfix_form(const std::string& str) : infix(str) {
	getPostfix();
};
stack<char> postfix_form::getPostfix() {
	bool expOperand = true;
	int balanse = 0;
	bool foundEq = false;
	stack<char> stack1(MAXSIZE); //symbol
	stack<char> stack2(MAXSIZE); //operarors

	for (char symbol : infix) {
		if (symbol == ' ' || symbol == '\t') continue;
		if ((symbol >= 'A') && (symbol <= 'Z') && (expOperand == true) && (foundEq == 0)) {
			stack1.push(symbol);
			entered[symbol - 'A'] = true;
			expOperand = false;
		}
		else if (symbol == '-' && expOperand) {
			stack2.push('~');
		}
		else if (((symbol == '-') || (symbol == '+') || (symbol == '*') || (symbol == '/')) && (expOperand == false) && (foundEq == 0)) {
			if (stack2.isEmpty() == 0) {//не пустой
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
		else if (symbol == '(' && expOperand) {
			stack2.push(symbol);
			balanse++;
		}

		else if (symbol == ')' && !expOperand && balanse > 0) {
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

	stack<char> result(MAXSIZE);
	while (!stack1.isEmpty()) {
		result.push(stack1.top());
		stack1.pop();
	}
	return result;
}
void postfix_form::inputValues()  {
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
double postfix_form::calculate() {
	stack<char> tmp2 = getPostfix();
	stack<double> tmp(tmp2.stract_size());

	while (tmp2.isEmpty() == 0) {
		if (tmp2.top() >= 'A' && tmp2.top() <= 'Z') {
			tmp.push(alphabet[tmp2.top() - 'A']);
			tmp2.pop();
		}
		else if (tmp2.top() == '~') {
			double value = tmp.top();
			tmp.pop();
			tmp.push(-value);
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
