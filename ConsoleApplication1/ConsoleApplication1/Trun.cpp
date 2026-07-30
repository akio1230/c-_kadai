#include "Trun.h"
#include <iostream>
#include "Swordman.h"
#include "Wizeman.h"
#include "Summoner.h"

void Trun::StartGame()
{
	// –¡•ûw‰c‚ÌƒLƒƒƒ‰ƒNƒ^[‚ğ“o˜^
	playerCamp.EntryCharacter(std::shared_ptr<Character>(new Swordman()));
	playerCamp.EntryCharacter(std::shared_ptr<Character>(new Wizeman()));
	playerCamp.EntryCharacter(std::shared_ptr<Character>(new Summoner()));

	// “Gw‰c‚ÌƒLƒƒƒ‰ƒNƒ^[‚ğ“o˜^
	enemyCamp.EntryCharacter(std::shared_ptr<Character>(new Swordman()));
	enemyCamp.EntryCharacter(std::shared_ptr<Character>(new Wizeman()));
	enemyCamp.EntryCharacter(std::shared_ptr<Character>(new Summoner()));
}


void Trun::Battle()
{
	int number;
	int a = 1;

	//Å‰‚Ìí—Í•\¦
	std::cout << "ƒQ[ƒ€ŠJn!" << std::endl;
	std::cout << "ŠJ–‹–¡•ûw‰cí—Í" << playerCamp.GetStrength() << std::endl;
	std::cout << "ŠJ–‹‘Šèw‰cí—Í" << enemyCamp.GetStrength() << std::endl;
	std::cout << "-------------------------------------------------" << std::endl;

	// “G‚©–¡•û‚Ìw‰c‚Ìí—Í‚ª0‚É‚È‚Á‚½‚çƒ‹[ƒv‚ğ”²‚¯o‚·
	while (!playerCamp.IsDead() && !enemyCamp.IsDead())
	{
		// –¡•û‚ÌƒLƒƒƒ‰‘I‚Ñ
		std::cout << a++ << "ƒ^[ƒ“–Ú" << std::endl;
		std::cout << "‚Ü‚¸‚ÍƒLƒƒƒ‰ƒNƒ^[‚Ì”Ô†‚ğ‘I‚ñ‚Å“ü—Í‚µ‚Ä‚­‚¾‚³‚¢" << std::endl;
		std::cout << "1:Œ•m" << std::endl;
		std::cout << "2:–‚–@g‚¢" << std::endl;
		std::cout << "3:¢Š«m" << std::endl;
		std::cout << "-------------------------------------------------" << std::endl;
		std::cout << "“ü—Í" << std::endl;
		std::cin >> number;

		// ‘I‚ñ‚¾ƒLƒƒƒ‰ƒNƒ^[‚Ìæ“¾
		std::shared_ptr<Character> player;
		player = playerCamp.GetCharacter(number - 1);

		// “G‚Ìƒ‰ƒ“ƒ_ƒ€ƒLƒƒƒ‰‘I‚Ñ
		int randamNum = rand() % 3;
		std::shared_ptr<Character> enemy;
		enemy = enemyCamp.GetCharacter(randamNum);

		std::cout << "-------------------------------------------------" << std::endl;
		std::cout << "–¡•ûw‰c‚©‚ç‚Í" << player->GetName() << "‚ğ‘I‚Ñ‚Ü‚µ‚½" << std::endl;
		std::cout << "‘Šèw‰c‚©‚ç‚Í" << enemy->GetName() << "‚ª‘I‚Î‚ê‚½" << std::endl;
		std::cout << "-------------------------------------------------" << std::endl;

		// –¡•û‚Ìs“®‘I‘ğ
		int actionNum;
		std::cout << "Ÿ‚ÉƒLƒƒƒ‰‚Ìs“®‚ğ”Ô†‚©‚ç‘I‚ñ‚Å‚­‚¾‚³‚¢" << std::endl;
		std::cout << "1:UŒ‚" << std::endl;
		std::cout << "2:–hŒä" << std::endl;
		std::cout << "-------------------------------------------------" << std::endl;
		std::cout << "“ü—Í" << std::endl;
		std::cin >> actionNum;

		std::cout << "-------------------------------------------------" << std::endl;

		if (actionNum == 1)
		{
			std::cout << "–¡•ûw‰c‚Ì" << player->GetName() << "‚ÍUŒ‚‚ğ‘I‚ñ‚¾" << std::endl;
			player->Attack();

		}
		else if (actionNum == 2)
		{
			std::cout << "–¡•ûw‰c‚Ì" << player->GetName() << "‚Í–hŒä‚ğ‘I‚ñ‚¾" << std::endl;
			player->Deffence();
		}

		std::cout << "-------------------------------------------------" << std::endl;

		// “G‚Ìƒ‰ƒ“ƒ_ƒ€‚Ès“®
		int randamAction = rand() % 2 + 1;
		
		if (randamAction == 1)
		{
			std::cout << "‘Šèw‰c‚Ì" << enemy->GetName() << "‚©‚ç‚ÍUŒ‚‚ª‘I‚Î‚ê‚½" << std::endl;
			enemy->Attack();
		}
		else if (randamAction == 2)
		{
			std::cout << "‘Šèw‰c‚Ì" << enemy->GetName() << "‚©‚ç‚Í–hŒä‚ª‘I‚Î‚ê‚½" << std::endl;
			enemy->Deffence();
		}
		
		std::cout << "-------------------------------------------------" << std::endl;

		// “G‚Æ–¡•û‚Æ‚Ìs“®‚ÌŒ‹‰Ê
		// UŒ‚“¯m
		if (actionNum == 1 && randamAction == 1)
		{
			// UŒ‚—Í‚ª‚‚¢‚Ù‚¤‚ª‘Šè‚Ìí—Í‚ğí‚ê‚é
			if (player->GetAttack() > enemy->GetAttack())
			{
				std::cout << "–¡•ûw‰c‚ÌUŒ‚‚ÌŸ—˜!" << std::endl;
				std::cout << "‘Šèw‰c‚É" << player->GetAttack() << "‚Ìƒ_ƒ[ƒW" << std::endl;
				enemyCamp.TakeDamage(player->GetAttack());
			}
			else if (player->GetAttack() < enemy->GetAttack())
			{
				std::cout << "‘Šèw‰c‚ÌUŒ‚‚ÌŸ—˜!" << std::endl;
				std::cout << "–¡•ûw‰c‚É" << enemy->GetAttack() << "‚Ìƒ_ƒ[ƒW" << std::endl;
				playerCamp.TakeDamage(enemy->GetAttack());
			}
			else
			{
				std::cout << "ƒhƒ[!" << std::endl;
			}
		}

		// ƒvƒŒƒCƒ„[‚ªUŒ‚:“G‚ª–hŒä
		else if (actionNum == 1 && randamAction == 2)
		{
			// –¡•ûw‰c‚ªŒ•m‚Ìê‡
			if (player->GetName() == "Œ•m" && enemy->GetName() == "Œ•m")
			{
				std::cout << "ƒhƒ[!" << std::endl;
			}
			else if (player->GetName() == "Œ•m" && enemy->GetName() == "–‚–@g‚¢")
			{
				std::cout << "‘Šèw‰c‚Ì–‚–@g‚¢‚ÌƒJƒEƒ“ƒ^[!" << std::endl;
				std::cout << "–¡•ûw‰c‚É" << player->GetAttack() * 2 << "‚Ìƒ_ƒ[ƒW" << std::endl;
				playerCamp.TakeDamage(player->GetAttack() * 2);
			}
			else if (player->GetName() == "Œ•m" && enemy->GetName() == "¢Š«m")
			{
				std::cout << "–¡•ûw‰c‚ÌŒ•m‚ÌƒNƒŠƒeƒBƒJƒ‹UŒ‚" << std::endl;
				std::cout << "‘Šèw‰c‚É" << player->GetAttack() * 2 << "‚Ìƒ_ƒ[ƒW" << std::endl;
				enemyCamp.TakeDamage(player->GetAttack() * 2);
			}

			// –¡•ûw‰c‚ª–‚–@g‚¢‚Ìê‡
			else if (player->GetName() == "–‚–@g‚¢" && enemy->GetName() == "Œ•m")
			{
				std::cout << "–¡•ûw‰c‚Ì–‚–@g‚¢‚ÌƒNƒŠƒeƒBƒJƒ‹UŒ‚" << std::endl;
				std::cout << "‘Šèw‰c‚É" << player->GetAttack() * 2 << "‚Ìƒ_ƒ[ƒW" << std::endl;
				enemyCamp.TakeDamage(player->GetAttack() * 2);
			}
			else if (player->GetName() == "–‚–@g‚¢" && enemy->GetName() == "–‚–@g‚¢")
			{
				std::cout << "ƒhƒ[!" << std::endl;
			}
			else if (player->GetName() == "–‚–@g‚¢" && enemy->GetName() == "¢Š«m")
			{
				std::cout << "‘Šèw‰c‚Ì¢Š«m‚ÌƒJƒEƒ“ƒ^[!" << std::endl;
				std::cout << "–¡•ûw‰c‚É" << player->GetAttack() * 2 << "‚Ìƒ_ƒ[ƒW" << std::endl;
				playerCamp.TakeDamage(player->GetAttack() * 2);
			}

			// –¡•ûw‰c‚ª¢Š«m‚Ìê‡
			else if (player->GetName() == "¢Š«m" && enemy->GetName() == "Œ•m")
			{
				std::cout << "‘Šèw‰c‚ÌŒ•m‚ÌƒJƒEƒ“ƒ^[!" << std::endl;
				std::cout << "–¡•ûw‰c‚É" << player->GetAttack() * 2 << "‚Ìƒ_ƒ[ƒW" << std::endl;
				playerCamp.TakeDamage(player->GetAttack() * 2);
			}
			else if (player->GetName() == "¢Š«m" && enemy->GetName() == "–‚–@g‚¢")
			{
				std::cout << "–¡•ûw‰c‚Ì¢Š«m‚ÌƒNƒŠƒeƒBƒJƒ‹UŒ‚" << std::endl;
				std::cout << "‘Šèw‰c‚É" << player->GetAttack() * 2 << "‚Ìƒ_ƒ[ƒW" << std::endl;
				enemyCamp.TakeDamage(player->GetAttack() * 2);
			}
			else if (player->GetName() == "¢Š«m" && enemy->GetName() == "¢Š«m")
			{
				std::cout << "ƒhƒ[!" << std::endl;;
			}
		}
		
		// ƒvƒŒƒCƒ„[‚ª–hŒä:“G‚ªUŒ‚
		else if (actionNum == 2 && randamAction == 1)
		{
			// –¡•ûw‰c‚ªŒ•m‚Ìê‡
			if (player->GetName() == "Œ•m" && enemy->GetName() == "Œ•m")
			{
				std::cout << "ƒhƒ[!" << std::endl;
			}
			else if (player->GetName() == "Œ•m" && enemy->GetName() == "–‚–@g‚¢")
			{
				std::cout << "‘Šèw‰c‚Ì–‚–@g‚¢‚ÌƒNƒŠƒeƒBƒJƒ‹UŒ‚" << std::endl;
				std::cout << "–¡•ûw‰c‚É" << enemy->GetAttack() * 2 << "‚Ìƒ_ƒ[ƒW" << std::endl;
				playerCamp.TakeDamage(enemy->GetAttack() * 2);
			}
			else if (player->GetName() == "Œ•m" && enemy->GetName() == "¢Š«m")
			{
				std::cout << "–¡•ûw‰c‚ÌŒ•m‚ÌƒJƒEƒ“ƒ^[!" << std::endl;
				std::cout << "‘Šèw‰c‚É" << enemy->GetAttack() * 2 << "‚Ìƒ_ƒ[ƒW" << std::endl;
				enemyCamp.TakeDamage(enemy->GetAttack() * 2);
			}

			// –¡•ûw‰c‚ª–‚–@g‚¢‚Ìê‡
			if (player->GetName() == "–‚–@g‚¢" && enemy->GetName() == "Œ•m")
			{
				std::cout << "–¡•ûw‰c‚Ì–‚–@g‚¢‚ÌƒJƒEƒ“ƒ^[!" << std::endl;
				std::cout << "‘Šèw‰c‚É" << enemy->GetAttack() * 2 << "‚Ìƒ_ƒ[ƒW" << std::endl;
				enemyCamp.TakeDamage(enemy->GetAttack() * 2);
			}
			else if (player->GetName() == "–‚–@g‚¢" && enemy->GetName() == "–‚–@g‚¢")
			{
				std::cout << "ƒhƒ[!" << std::endl;
			}
			else if (player->GetName() == "–‚–@g‚¢" && enemy->GetName() == "¢Š«m")
			{
				std::cout << "‘Šèw‰c‚Ì¢Š«m‚ÌƒNƒŠƒeƒBƒJƒ‹UŒ‚" << std::endl;
				std::cout << "–¡•ûw‰c‚É" << enemy->GetAttack() * 2 << "‚Ìƒ_ƒ[ƒW" << std::endl;
				playerCamp.TakeDamage(enemy->GetAttack() * 2);
			}

			// –¡•ûw‰c‚ª¢Š«m‚Ìê‡
			if (player->GetName() == "¢Š«m" && enemy->GetName() == "Œ•m")
			{
				std::cout << "‘Šèw‰c‚ÌŒ•m‚ÌƒNƒŠƒeƒBƒJƒ‹UŒ‚" << std::endl;
				std::cout << "–¡•ûw‰c‚É" << enemy->GetAttack() * 2 << "‚Ìƒ_ƒ[ƒW" << std::endl;
				playerCamp.TakeDamage(enemy->GetAttack() * 2);
			}
			else if (player->GetName() == "¢Š«m" && enemy->GetName() == "–‚–@g‚¢")
			{
				std::cout << "–¡•ûw‰c‚Ì¢Š«m‚ÌƒJƒEƒ“ƒ^[!" << std::endl;
				std::cout << "‘Šèw‰c‚É" << enemy->GetAttack() * 2 << "‚Ìƒ_ƒ[ƒW" << std::endl;
				enemyCamp.TakeDamage(enemy->GetAttack() * 2);
			}
			else if (player->GetName() == "¢Š«m" && enemy->GetName() == "¢Š«m")
			{
				std::cout << "ƒhƒ[!" << std::endl;
			}
		}
		
		// –hŒä“¯m
		else if (actionNum == 2 && randamAction == 2)
		{
			std::cout << "—¼•û–hŒä‚Å‰½‚à‹N‚ç‚È‚©‚Á‚½" << std::endl;
		}

		std::cout << "-------------------------------------------------" << std::endl;
		std::cout << "ƒ^[ƒ“I—¹–¡•ûw‰cí—Í:" << playerCamp.GetStrength() << std::endl;
		std::cout << "ƒ^[ƒ“I—¹‘Šèw‰cí—Í:" << enemyCamp.GetStrength() << std::endl;
		std::cout << "-------------------------------------------------" << std::endl;
	}

	if (playerCamp.IsDead())
	{
		std::cout << "‘Šèw‰c‚ÌŸ—˜!" << std::endl;
	}
	else
	{
		std::cout << "–¡•ûw‰c‚ÌŸ—˜!" << std::endl;
	}

}