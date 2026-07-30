#include "Wizeman.h"
#include <iostream>

Wizeman::Wizeman()
{
	name = "–‚–@Žg‚¢";
	attack = 30;
}

void Wizeman::Attack()
{
	std::cout << name << "‚Ì–‚–@‚ÌUŒ‚" << std::endl;
}

void Wizeman::Deffence()
{
	std::cout << name << "‚Ì–‚–@‚Ì‚‚Ì–hŒä‚µ‚½" << std::endl;
}