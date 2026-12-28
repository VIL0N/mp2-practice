#ifndef POSTFIX_H
#define POSTFIX_H

#include <iostream>
#include <string>
#include "stack.h"
#define MAXSIZE 100

class postfix_form {
	std::string infix;

	struct Operand {
		std::string name;
		double value;
	};
	stack<Operand> operands;

	bool contains(const std::string& name) const;
	double getValue(const std::string& name) const;

public:
	void inputValues(std::istream& input = std::cin, std::ostream& output = std::cout);
	int priority(char symbol) const;
	postfix_form(const std::string& str);
	stack<std::string> getPostfix();
	double calculate();
};

#endif // !POSTFIX_H
