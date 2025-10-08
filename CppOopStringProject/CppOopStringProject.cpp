#include <iostream>
#include "String.h"
#include <string>

int main()
{
    String s1("Hello world");
    std::cout << s1 << "\n";

    String s2("$$$$$");
    s1.Insert(5, s2); // Hello$$$$$ world
    s1.Append(s2);    // Hello$$$$$ world$$$$$
    s1.Append("AAAAA");
    std::cout << s1 << "\n";

    try
    {
        std::cout << s1.Substring(5, 10) << "\n";
        s1.Erase(5, 10);
        std::cout << s1 << "\n";
    }
    catch (std::exception ex)
    {
        std::cout << ex.what() << "\n";
    }

    /*String s2(20, '*');
    std::cout << s2 << "\n";

    String s3(s2);
    std::cout << s3 << "\n";

    String s4(std::move(s3));
    std::cout << s4 << "\n";*/


}
