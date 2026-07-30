#pragma once
#include "Character.h"
#include <memory>
#include <vector>

class Camp
{
public:
	Camp();

	// キャラクターを登録する関数
	void EntryCharacter(std::shared_ptr<Character> ch);

	// 数字を入力して特定のキャラクターをとるための関数
	std::shared_ptr<Character> GetCharacter(int num);

	// ダメージ受ける関数
	void TakeDamage(int damage);

	// ゲッター関数
	int GetStrength() const;

	// 戦力が0かどうか
	bool IsDead() const;

private:
	int strength;
	std::vector<std::shared_ptr<Character>> charas;
};

