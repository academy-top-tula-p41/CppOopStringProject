#include <iostream>
#include "String.h"

int main()
{
    String s1("Hello world");
    std::cout << s1 << "\n";

    String s2(20, '*');
    std::cout << s2 << "\n";

    String s3(s2);
    std::cout << s3 << "\n";

    String s4(std::move(s3));
    std::cout << s4 << "\n";

}
