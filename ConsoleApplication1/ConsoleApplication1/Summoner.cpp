#include "Summoner.h"
#include <iostream>

Summoner::Summoner()
{
	name = "¢Š«m";
	attack = 20;
}

void Summoner::Attack()
{
	std::cout << name << "‚ªUŒ‚‚µ‚½" << std::endl;
}

void Summoner::Deffence()
{
	std::cout << name << "‚ª–hŒä‚µ‚½" << std::endl;
}