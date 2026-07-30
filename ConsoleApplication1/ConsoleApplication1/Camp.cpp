#include "Camp.h"

Camp::Camp()
{
	strength = 300;
}

void Camp::EntryCharacter(std::shared_ptr<Character> ch)
{
	// ––”ö‚É’Ç‰Á
	charas.push_back(ch);
}

std::shared_ptr<Character> Camp::GetCharacter(int num)
{
	return charas[num];
}

void Camp::TakeDamage(int damage)
{
	strength -= damage;

	if (strength <= 0)
	{
		strength = 0;
	}
}

int Camp::GetStrength() const
{
	return strength;
}

// 0‚È‚ç true
bool Camp::IsDead() const
{
	return strength == 0;
}