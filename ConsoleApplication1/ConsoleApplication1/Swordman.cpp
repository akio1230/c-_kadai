#include "Swordman.h"
#include <iostream>

Swordman::Swordman()
{
	name = "Œ•Žm";
	attack = 50;
}

void Swordman::Attack()
{
	std::cout << name << "‚ªUŒ‚‚µ‚½" << std::endl;
}

void Swordman::Deffence()
{
	std::cout << name << "‚ª–hŒä‚µ‚½" << std::endl;
}