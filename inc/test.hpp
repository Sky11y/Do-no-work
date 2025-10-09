#pragma once

#include <SFML/Graphics.hpp>
#include <iostream>

class Test
{
	Test() { std::cout << "Hello" << std::endl; }
	~Test() = default;
};
