#include "Swordman.h"
#include <iostream>

Swordman::Swordman()
{
	name = "Œ•Žm";
	attack = 50;
}

void Swordman::Attack()
{
	std::cout << name << "‚ÌŒ•‚Ìˆê‘M‚ÌUŒ‚" << std::endl;
}

void Swordman::Deffence()
{
	std::cout << name << "‚ÌŒ•‚Å‚Ì–hŒä" << std::endl;
}