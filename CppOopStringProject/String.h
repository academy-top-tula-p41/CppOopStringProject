#pragma once
#include <cstring>
#include <iostream>
#include <exception>

class String
{
	char* c_str;
	size_t length;
public:
	String();
	String(const char* c_str);
	String(size_t length, char symbol);

	String(const String& other);
	String(String&& other) noexcept;

	String& operator=(const char* c_str);
	String& operator=(char symbol);
	String& operator=(const String& other);
	String& operator=(String&& other) noexcept;

	char& at(size_t index);
	const char& at(size_t index) const;

	char& operator[](size_t index);
	const char& operator[](size_t index) const;

	String& Erase(int position, int length);

	String& Insert(int position, String str);
	String& Insert(int position, const char* c_str);

	String& Append(String str);
	String& Append(const char* c_str);

	String& operator+=(String str);
	String& operator+=(const char* c_str);

	String operator+(String str);
	String operator+(const char* c_str);

	String Substring(int position, int length);

	friend std::ostream& operator<<(std::ostream& out, const String& s);

	~String();
};

