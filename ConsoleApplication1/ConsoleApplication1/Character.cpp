#include "Character.h"
Character::Character()
{
	std::string name = "";
	int attack = 0;
}

Character::~Character()
{

}

int Character::GetAttack() const
{
	return attack;
}

std::string Character::GetName() const
{
	return name;
}