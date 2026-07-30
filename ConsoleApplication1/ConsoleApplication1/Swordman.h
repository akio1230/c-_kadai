#pragma once
#include "Character.h"

class Swordman : public Character
{
public:
	Swordman();

	void Attack() override;

	void Deffence() override;
};

