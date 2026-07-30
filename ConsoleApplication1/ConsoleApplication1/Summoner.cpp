#include "Summoner.h"
#include <iostream>

Summoner::Summoner()
{
	name = "¢Š«m";
	attack = 20;
}

void Summoner::Attack()
{
	std::cout << name << "‚Ì¢Š«‚µ‚½–‚•¨‚Å‚ÌUŒ‚" << std::endl;
}

void Summoner::Deffence()
{
	std::cout << name << "‚Ì¢Š«‚µ‚½–‚•¨‚ğ“÷•Ç‚É‚µ‚½–hŒä" << std::endl;
}