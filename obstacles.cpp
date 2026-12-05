#include <iostream>
#include <string>
#include <Windows.h>
#include "obstacles.h"
#include <algorithm>
#include "rooms.hpp"

using namespace std;




 int level = 0, xp = 0, health = 0, maxHealth = 0, nextlevel = 0, heal = 0;
 int monsterHealth = 0;
 int monsterHP = 0;
 int monsterXP = 0;
 int monsterLevel = 0;
 int monstersDefeated = 0;

std::string monsterName[] = { "The IRS", " Your mother in law", " The goverment" };
int currentMonsterName = 3;
std::string currentMonster = " ";

int obstacles() {
	level = 0;
	xp = 0;
	maxHealth = 100;
	health = maxHealth;
	nextlevel = 5;
	monstersDefeated = 0;
	
	

	return 0;
 }



bool Isplayerdeadaf()
{
	return health <= 0;
}




void HealPlayer(int amount)
{
	if (amount < 0)
	{
		return;
	}
	health = min(maxHealth, health + amount);
}


void DamagePlayer(int amount)
{
	if (amount < 0)
	{
		return;
	}
	health = max(0, health - amount);
}


int GetMonstersDefeated()
{
	return monstersDefeated;
}


bool AllMonstersDefeated()
{
	return monstersDefeated >= 3;
}


void EnterRoom()
{
	if (AllMonstersDefeated())
	{
		std::cout << "Game defeated. No more monsters.\n";
		return;
	}

	CreateMonster();
	currentMonster = monsterName[rand() % currentMonsterName];
	std::cout << "You enter a room and make eye contact with : " << currentMonster << "!\n";
	Sleep(1000);
	Combat();

	if (Isplayerdeadaf())
	{
		std::cout << "You have been defeated by : " << currentMonster << "!\n";
		Sleep(1000);
		std::cout << "Game Over! You have lost the game. How? \n";
		Sleep(1000);
		return;
	}


	

	else
	{
		monstersDefeated++;
		std::cout << "You have defeated : " << currentMonster << "!\n";
		Sleep(1000);
		std::cout << "You get " << monsterXP << " XP!\n";
		xp += monsterXP;
		Sleep(1000);
		if (xp >= nextlevel)
		{
			level++;
			maxHealth += 2;
			nextlevel += 1;
			std::cout << "Congratulations! You leveled up to level " << level << "If you even care!\n";
			std::cout << "Your max health is now " << maxHealth << ".\n";
			Sleep(1000);
		}
	}


}









void combat() {

	CombatHUD();

	int PlayerAttack = 8 * level / 2;
	int playerDamage = 10 + (level * 5);
	int monsterAttack = 6 * monsterLevel / 2;
	if (maxHealth >= 1 && monsterLevel >= 1) {
		std::cout << "\n";
		std::cout << "1. Attack\n";
		std::cout << "2. Block\n";
		std::cout << "3. I won't lie. run for your life.\n";
		std::cout << "\n";
		std::cin >> PlayerAttack;

		if (PlayerAttack == 1) {

			std::cout << "You attempted to attack the " << currentMonster << " and look at that! you did " << playerDamage << std::endl;
			monsterHP = monsterHP - playerDamage;
			Sleep(1000);
			Combat();
			if (monsterHP >= 1) {
				std::cout << "\n";
				std::cout << "Monster attacking...\n";
				health = health - monsterAttack;
				std::cout << "You suffered " << monsterAttack << " hp " << health << std::endl;

			}
			else if (monsterHP <= 0) {
				monsterHP = 0;
			}
			Sleep(1000);
			Combat();
		}


		if (PlayerAttack == 2) {

			std::cout << "You decide to block\n";
			int i = rand() % 100 + 1;
			if (i <= 50) {
				std::cout << "Hooray! You blocked that attack! Who wouldve thought?\n";
				heal = level * 10 / 2;
				std::cout << "You regain " << heal << "health. You're welcome.\n";
				HealPlayer(heal);
				Sleep(1000);
				Combat();
			}
			else {
				std::cout << "Well. That went smoothly. You got brutally attacked for" << monsterAttack << "Current HP : " << health << std::endl;
				Sleep(1000);
				Combat();
			}

		}

		else if (PlayerAttack == 3) {
			std::cout << "You decide to run away. Kind of a cowardly move but I respect it.\n\n";
			int x = rand() % 100 + 1;
			if (x >= 50) {
				std::cout << " Escape succesful.\n\n";


			}
			else {
				std::cout << "Didn't run fast enough buddy.\n";
				std::cout << "You get fiercely mauled.\n";
				DamagePlayer(monsterAttack + 10);
				std::cout << "You suffered " << monsterAttack + 10 << "Your current health is " << health << std::endl;
				Sleep(1000);
				Combat();
			}
		}

		else {
			std::cout << "Invalid choice.\n";
			Sleep(500);


		}
	}
}

	


void CombatHUD()
{
	Sleep(500);
	system("cls");
	Sleep(500);
	system("cls");

	std::cout << "Monster: " << currentMonster << "\n"
		<< "Monster health: " << monsterHP << "\n"
		<< "Monster level: " << monsterLevel << "\n\n"
		<< "Player health: " << health << "/" << maxHealth << "\n"
		<< "Player level: " << level << "\n";


}


void CreateMonster()
{
	
	monsterLevel = (rand() % 3) + level;
	monsterHP = 20 + (monsterLevel * 10);
	monsterXP = monsterHP;
	
}
