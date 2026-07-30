#include "Wizeman.h"
#include <iostream>

Wizeman::Wizeman()
{
	name = "–‚–@Žg‚¢";
	attack = 30;
}

void Wizeman::Attack()
{
	std::cout << name << "‚ªUŒ‚‚µ‚½" << std::endl;
}

void Wizeman::Deffence()
{
	std::cout << name << "‚ª–hŒä‚µ‚½" << std::endl;
}