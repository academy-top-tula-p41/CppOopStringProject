#include "String.h"

String::String()
	: length{}, c_str{} {}

String::String(const char* c_str)
	: length{ std::strlen(c_str) }
{
	this->c_str = new char[this->length + 1];
	strcpy_s(this->c_str, this->length + 1, c_str);
}

String::String(size_t length, char symbol)
	: length{ length }
{
	this->c_str = new char[this->length + 1];

	for (int i{}; i < this->length; i++)
		this->c_str[i] = symbol;

	this->c_str[this->length] = '\0';
}

String::String(const String& other)
	: length{ other.length }
{
	this->c_str = new char[this->length + 1];
	strcpy_s(this->c_str, this->length + 1, other.c_str);
}

String::String(String&& other) noexcept
	: length{ other.length },
	c_str{ other.c_str }
{
	other.length = 0;
	other.c_str = nullptr;
}

String& String::operator=(const char* c_str)
{
	delete[] this->c_str;
	this->length = strlen(c_str);
	this->c_str = new char[this->length + 1];

	strcpy_s(this->c_str, this->length + 1, c_str);

	return *this;
}

String& String::operator=(char symbol)
{
	delete[] this->c_str;
	this->length = 1;
	this->c_str = new char[2];
	this->c_str[0] = symbol;
	this->c_str[1] = '\0';

	return *this;
}

String& String::operator=(const String& other)
{
	if (&other == this)
		return *this;

	delete[] this->c_str;
	this->length = other.length;
	this->c_str = new char[this->length + 1];

	strcpy_s(this->c_str, this->length + 1, other.c_str);

	return *this;
}

String& String::operator=(String&& other) noexcept
{
	if (&other == this)
		return *this;

	delete[] this->c_str;
	this->length = other.length;
	this->c_str = other.c_str;

	other.length = 0;
	other.c_str = nullptr;

	return *this;
}

char& String::at(size_t index)
{
	if (index < 0 || index >= this->length)
		throw std::out_of_range("out of string's length");
	
	return this->c_str[index];
}

const char& String::at(size_t index) const
{
	if (index < 0 || index >= this->length)
		throw std::out_of_range("out of string's length");

	return this->c_str[index];
}

String::~String()
{
	delete[] c_str;
}

std::ostream& operator<<(std::ostream& out, const String& s)
{
	out << s.c_str;
	return out;
}
