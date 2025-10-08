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

char& String::operator[](size_t index)
{
	return this->c_str[index];
}

const char& String::operator[](size_t index) const
{
	return this->c_str[index];
}

String& String::Erase(int position, int length)
{
	if(position < 0 || position >= this->length 
		|| length < 0 || position + length >= this->length)
		throw std::out_of_range("out of string's length");

	char* new_cstr = new char[this->length - length + 1];
	int index_new{};

	for (int i{}; i < position; i++)
		new_cstr[index_new++] = this->c_str[i];
	for(int i{ position + length }; i < this->length; i++)
		new_cstr[index_new++] = this->c_str[i];

	new_cstr[index_new] = '\0';

	delete[] this->c_str;
	this->length -= length;
	this->c_str = new_cstr;

	return *this;
}

String& String::Insert(int position, String str)
{
	char* new_cstr = new char[this->length + str.length + 1];

	int index_new{};
	for (int i{}; i < position; i++)
		new_cstr[index_new++] = this->c_str[i];
	for (int i{}; i < str.length; i++)
		new_cstr[index_new++] = str.c_str[i];
	for (int i{ position }; i < this->length; i++)
		new_cstr[index_new++] = this->c_str[i];
	
	new_cstr[index_new] = '\0';

	delete[] this->c_str;
	this->c_str = new_cstr;
	this->length += str.length;

	return *this;
}

String& String::Insert(int position, const char* c_str)
{
	return this->Insert(position, String(c_str));
}

String& String::Append(String str)
{
	char* new_cstr = new char[this->length + str.length + 1];
	int index_new{};

	for (int i{}; i < this->length; i++)
		new_cstr[index_new++] = this->c_str[i];

	for (int i{}; i < str.length; i++)
		new_cstr[index_new++] = str.c_str[i];

	new_cstr[index_new] = '\0';

	delete[] this->c_str;
	this->c_str = new_cstr;
	this->length += str.length;

	return *this;
}

String& String::Append(const char* c_str)
{
	return this->Append(String(c_str));
}

String& String::operator+=(String str)
{
	return this->Append(str);
}

String& String::operator+=(const char* c_str)
{
	return this->Append(c_str);
}

String String::operator+(String str)
{
	String new_str(*this);
	new_str.Append(str);
	return new_str;
}

String String::operator+(const char* c_str)
{
	return *this + String(c_str);
}

String String::Substring(int position, int length)
{
	if (position < 0 || position >= this->length
		|| length < 0 || position + length >= this->length)
		throw std::out_of_range("out of string's length");

	char* new_cstr = new char[length + 1];
	for (int i{}; i < length; i++)
		new_cstr[i] = this->c_str[position + i];
	
	new_cstr[length] = '\0';

	return String(new_cstr);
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
