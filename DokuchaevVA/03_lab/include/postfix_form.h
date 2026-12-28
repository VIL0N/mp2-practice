#include <iostream>
#include "stack.h"
#define MAXSIZE 100
#ifndef POSTFIX_H
#define POSTFIX_H
class postfix_form {
	std::string infix; // то что дано
	double alphabet[26]{};// алфавит букв, тут все буквы перечислены. —юда же будем вводить значени€
	bool entered[26]{};//есть или нет буква? узнаем отсюда
public:
	void inputValues(); //вводим значени€ букв
	int priority(char symbol) const;
	postfix_form(const std::string& str);
	stack<char> getPostfix();
	double calculate();
	//сделать const, + вектор пар название значение
};

#endif // !POSTFIX_H
