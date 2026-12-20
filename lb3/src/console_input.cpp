#include "console_input.h"

#include <iostream>
#include <string>

using namespace std;

ConsoleInput::ConsoleInput(const KeyBindings& key_bindings) : key_bindings_(key_bindings){}

bool ConsoleInput::ReadAction(GameAction& action) {
	string word;
	cin >> word;
	if (word.size() != 1) 
		return false ;
	return key_bindings_.FindAction(word[0], action);
}


int ConsoleInput::ReadNumber() {
	int number;	
	if (cin >> number)
		return number;
	SkipBadInput();
	return -1; 
}
bool ConsoleInput::ReadCell(int& x, int& y){ 
	if (cin >> x >>y)
		return true;
	SkipBadInput();
	return false ;
}

bool ConsoleInput::IsClosed() const{
	return cin.eof();
}

//пропускаем строку если ввели не число
void ConsoleInput::SkipBadInput() {
	if (cin.eof())
		return;
	cin.clear();
	cin.ignore(10000, '\n');
}