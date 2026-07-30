#pragma once
#include "Character.h"

class Wizeman : public Character
{
public:
	Wizeman();

	void Attack() override;

	void Deffence() override;
};

