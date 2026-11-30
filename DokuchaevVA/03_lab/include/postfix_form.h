#include <iostream>
#include "stack.h"
#define MAXSIZE 100
#ifndef POSTFIX_H
#define POSTFIX_H
class postfix_form {
	std::string infix; // то что дано
	stack<char> postfix; //форма финальна€
	double alphabet[26]{};// алфавит букв, тут все буквы перечислены. —юда же будем вводить значени€
	bool entered[26]{};//есть или нет буква? узнаем отсюда
public:
	int priority(char symbol);
	postfix_form(const std::string& str);
	void getPostfix();
	void inputValues(); //вводим значени€ букв
	double calculate();

};

#endif // !POSTFIX_H
