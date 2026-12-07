#include <iostream>
#include <string>
#include <Windows.h>
#include "obstacles.h"
#include <algorithm>
#include <array>
#include <limits>


using namespace std;



struct Player {
 int level = 0, 
xp = 0, 
health = 100, 
maxHealth = 100, 
nextlevel = 0, 
heal = 0;
};

struct Monster {
 int monsterHP = 0;
 int monsterXP = 0;
 int monsterLevel = 0;
 int monstersDefeated = 0;
const int TotalMonsters = 3;
};

string monsterName[] =
{
"The IRS",
"Your mother in Law",
"The goverment"
};

string currentMonster;


void obstacles() {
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
	return monstersDefeated >= TotalMonsters;
}


void EnterRoom()
{
	if (AllMonstersDefeated())
	{
		std::cout << "Game defeated. No more monsters.\n";
		return;
	}

	int encounterChance = rand() % 2;

	if (encounterChance == 0)
	{
		cout << "Lucky you. this room is empty\n" ;
		return;
	}
	
	CreateMonster();
	currentMonster = monsterName[monstersDefeated];
	std::cout << "You enter a room and make eye contact with : " << currentMonster << "!\n";
	sleep(1500);
	CombatResults = Combat();

	if ( result == PlayerDefeated )
	{
		std::cout << "You have been defeated by : " << currentMonster << "!\n";
		Sleep(1500);
		std::cout << "Game Over! You have lost the game. How? \n";
		Sleep(1500);
		return;
	}
	
	else
	{
		monstersDefeated++;
		std::cout << "You have defeated : " << currentMonster << " !\n";
		Sleep(1500);
		std::cout << "You get " << monsterXP << " XP!\n";
		xp += monsterXP;
		Sleep(1500);
		if (xp >= nextlevel)
		{
			level++;
			maxhealth += 2;
			nextlevel += 1;
			std::cout << "Congratulations! You leveled up to level " << level << " If you even care!\n";
			Sleep(1500);
			std::cout << "Your max health is now " << maxHealth << ".\n";
			Sleep(1500);
		}
	}


}

CombatResults Combat() {
while (health > 0 && monsterHP > 0) {

	CombatHUD();

	//int PlayerAttack = 8 * level / 2;
	
	
	//if (maxHealth >= 1 && monsterLevel >= 1) {

	int choice;
	std::cout << "\n";
		std::cout << "1. Attack\n";
		std::cout << "2. Block\n";
		std::cout << "3. I won't lie. Run for your life.\n";
		std::cout << "\n";
	std:: <<  " >>\n" ;
		std::cin >> choice;

		if (!( cin >> choice))  {
			cin.clear();
			cin.ignore(numeric_limits<streamsize>::max(), '\n');
			std::cout << "Nope. Very invalid input.\n";
			continue;
		}
	
    int playerDamage = 10 + (level * 5);
	int monsterAttack = 6 * monsterLevel / 2;

	if (choice == 1) {
	
			std::cout << "You attempted to attack the " << currentMonster << " and look at that! you did " << playerDamage << std::endl;
			Sleep(1500);
		
		
			if (monsterHP <= 0) {
				monsterHP = 0;
				return MonstersDefeated;
			}
			Sleep(1500);
			Combat();
		}

	std::cout << "\nThe monster charges at you!\n" ;
	Sleep(1500);
	DamagePlayer(monsterAttack);
	cout << "After being brutally mauled,, you suffer " << monsterAttack << " Damage! Ouch!\n";
	Sleep(1500);
}
	


		if (choice == 2) {

			std::cout << "You decide to block. Sure, why not?\n";
			int i = rand() % 100 + 1;
			if (i <= 50) {
				std::cout << "Hooray! You blocked that attack! Who would've thought?\n";
				int heal = level * 10 / 2;
				std::cout << "You regain " << heal << "health. You're welcome.\n";
				HealPlayer(heal);
				Sleep(1500);
			}
			else {
				std::cout << "Well. That went smoothly. You got brutally attacked for" << DamagePlayer(monsterAttack) << "\nCurrent HP :" << health << "|" << maxHealth;
				Sleep(1500);
			}

		}
			else {
				cout << "Nope. Very invalid input.\n";
				continue;
			}
	if (health <=  0) {
		return PlayerDefeated;
	}
	
		

		else if (choice == 3) {
			std::cout << "You decide to run away. Kind of a cowardly move but I respect it.\n\n";
			Sleep(1500);
			int x = rand() % 100 + 1;
			if (x >= 50) {
				std::cout << " Escape succesful.\n\n";
				Sleep(1000);


			}
			else {
				std::cout << "Didn't run fast enough buddy.\n";
				std::cout << "You get fiercely mauled.\n";
				DamagePlayer(monsterAttack);
				std::cout << "You suffered " << DamagePlayer(monsterAttack) << "Your current health is " << health << std::endl;
				Sleep(1500);
				
			}
		}

		else {
			std::cout << "Invalid choice.\n";
			Sleep(500);


		}
	if (health <=  0) {
		return PlayerDefeated;
	}
	return MonstersDefeated;
}
	
	}
}


void CombatHUD()
{
	Sleep(500);
	system("cls");
	Sleep(500);
	system("cls");

	std::cout << " |===============================| ";
	std::cout << "  FIGHT\n ";
	std::cout << " |===============================| ";
	
	

	std::cout << "Monster: " << currentMonster << "\n"
		<< "Monster health: " << monsterHP << "\n"
		<< "Monster level: " << monsterLevel << "\n\n"
		
		<< "Player health: " << health << "|" << maxHealth << "\n"
		<< "Player level: " << level << "\n";
	std::cout << " |===============================| ";


}


void CreateMonster()
{
	
	monsterLevel = max(1, (rand() % 3) + level; //ensures monsters never deal 0 damage
	monsterHP = 20 + (monsterLevel * 10);
	monsterXP = monsterHP;
	
}
