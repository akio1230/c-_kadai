#pragma once
#include "Character.h"
#include <memory>
#include <vector>

class Camp
{
public:
	Camp();

	void EntryCharacter(std::shared_ptr<Character> ch);



private:
	int strength;
	std::vector<std::shared_ptr<Character>> charas;
};

