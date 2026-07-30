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
	
	// ゲッター関数と言って private メンバ変数を外部に渡すものらしい
	int GetAttack() const;

	std::string GetName() const;

protected:
	std::string name;
	int attack = 0;
};


