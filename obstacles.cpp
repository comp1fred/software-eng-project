#include <iostream>
#include <string>
#include <Windows.h>
using namespace std;

void HUD();
void Combat();
void CombatHUD();
void Moving();
void CreateMonster();

std::string name = " ", race = " ", sex = "";
int level = 0, xp = 0, health = 0, totalHealth = 0, maxHealth = 0, nextlevel = 0, heal = 0;
int monsterHealth = 0;
int monsterHP = 0;
int monsterXP = 0;
int monsterLevel = 0;

std::string monsterName[] = { "Goblins", "Your boss", "The goverment" };
int currentMonsterName = 1;
std::string currentMonster = " ";

int obstacles() {
	level = 1;
	xp = 0;
	health = 100;
	totalHealth = health;
	nextlevel = 77;
	maxHealth = totalHealth;



	system("pause");
	return 0;
 }

void HUD()
{
	Sleep(500);
	system("cls");
	std::cout << "Name: " << name << " | Race: " << race << " | Sex: " << sex << " | Level: " << level << " | XP: " << xp << "/" << nextlevel << " | Health: " << health << "/" << totalHealth << std::endl;
	Moving();
}
void Moving()
{
	int choice;
	std::cout << "\n\n";
	std::cout << "1. move left\n";
	std::cout << "2. move right\n";
	std::cout << "3. relax\n";
	std::cout << "\n";

	std::cin >> choice;
	if (choice == 1)
	{
		int temp = rand() % 100 + 1;
		std::cout << "You move left and...\n";
		if (temp <= 50) {
			CreateMonster();
			std::string tempname = monsterName[rand() % currentMonsterName];
			std::cout << "run straight into a" << tempname << "nice done!\n";
			currentMonster = tempname;
			Sleep(1000);
			Combat();

		}
		std::cout << "You keep company to the dustbunnies.\n";
		Sleep(1000);
		HUD();
		Moving();

	}
	else if (choice == 2)
	{
		int temp = rand() % 100 + 1;
		std::cout << "You move right and...\n";
		if (temp <= 50) {
			CreateMonster();
			std::string tempname = monsterName[rand() % currentMonsterName];
			std::cout << "run straight into a" << tempname << "nice done!\n";
			currentMonster = tempname;
			Sleep(1000);
			Combat();

		}
		std::cout << "You keep company to the dustbunnies.\n";
		Sleep(1000);
		HUD();
		Moving();
	}
	else if (choice == 3)
	{
		std::cout << "You decide to relax and enjoy this moment of nothingness. This is your day off afterall.\n";
		if (totalHealth <= 99) {
			totalHealth += 10 * level;
		}
		std::cout << "You've regain some health. you know what? good call." << totalHealth << std::endl;
		Sleep(1000);
		HUD();

	}
	else
	{
		std::cout << "Invalid choice. You stay in place.\n";
	}
}

void Combat()
{
	CombatHUD();
	int PlayerAttack = 8 * level / 2;
	int playerDamage = 6 * monsterLevel / 2;
	if(totalHealth >= 1 && monsterLevel >= 1) {
		std::cout << "\n";
		std::cout << "1. Attack\n";
		std::cout << "2. Block\n";
		std::cout << "3. I won't lie. run for your life.\n";
		std::cout << "\n";
		std::cin >> PlayerAttack;

		if (PlayerAttack == 1) {
		}
		if (PlayerAttack == 2) {
		}
		if (PlayerAttack == 3) {
		}
		else {
			std::cout << "Invalid choice.\n";
			Sleep(500);
			Moving();

		}
}

void CombatHUD()
{
	Sleep(500);
	system("cls");
	std::cout << "Name :" << name << "     |     Monster name: " << currentMonster << "\nHealth: " << totalHealth << "	 |     Monster Health: " << monsterHP << "\nLevel: " << level << "     |     Monster Level: " << monsterLevel << std::endl;


}


void CreateMonster()
{
	monsterHP = 30;
	monsterLevel = (rand() % 3) + level;
	//if (monsterLevel == 0)
	//{
	//	monsterLevel = (rand() % 3) + level;
		
	}

//monsterHP = (rand() % 30) * totalHealth;
	//if (monsterHP == 0) {
	//	monsterHP = (rand() % 30) * totalHealth;
	//}
	monsterXP = monsterHP;
	if (monsterHP == 0) 
		CreateMonster();
	if (monsterLevel == 0)
		CreateMonster();
	
}
