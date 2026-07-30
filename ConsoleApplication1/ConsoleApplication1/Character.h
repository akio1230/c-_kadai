#pragma once
#include <string>

class Character
{
public:
	Character();

	virtual ~Character();
	
public:
	
	virtual void Attack() = 0;

	virtual void Deffence() = 0;

protected:
	std::string name;
	int attack = 0;
};


