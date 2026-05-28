#include <iostream>

#include "unicode_conversion.h"

int main()
{
	std::u16string s = u"Hello, world! 吾輩は猫である";
	std::string t = convert_utf16_to_utf8(s);
	std::u16string u = convert_utf8_to_utf16(t);
	std::string v = convert_utf16_to_utf8(u);
	std::cout << t << std::endl;
	std::cout << v << std::endl;
	return 0;
}
