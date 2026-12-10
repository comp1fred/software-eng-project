#include <iostream>
#include <string>
#include <ctime>
#include "obstacles.h"
#include <algorithm>
#include <limits>
#include <Windows.h>
 



using namespace std;

int level = 0, xp = 0, health = 70, maxHealth = 100, nextlevel = 0, heal = 0;



int monsterHP = 0;
int monsterXP = 0;
int monsterLevel = 0;

int monstersDefeated = 0;
int playersDefeated = 0;
const int TotalMonsters = 3;
int Score = 0;
string monsterName[] =
{
"THE IRS",
"YOUR MOTHER IN LAW",
"THE GOVERNMENT"
};

string currentMonster;


void Obstacles()
{

	level = 0;
	xp = 0;
	maxHealth = 100;
	health = maxHealth;
	nextlevel = 5;
	monstersDefeated = 0;
	playersDefeated = 0;
	Score = 0;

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

int GetPlayersDefeated()
{
	return playersDefeated;
}


bool AllMonstersDefeated()
{
	return monstersDefeated >= TotalMonsters;
}


void EnterRoom()
{

	
	if (AllMonstersDefeated())
	{
		std::cout << "\n\nGame defeated. No more monsters.\n";
		return;
	}

	int encounterChance = rand() % 2;

	if (encounterChance == 0)
	{
		cout << "\n\nLucky you. This room is empty.\n";
		return;
	}

	CreateMonster();
	currentMonster = monsterName[monstersDefeated];
	std::cout << "\n\nYou enter a room and make eye contact with : " << currentMonster << " !\n";
		 
	 CombatResults result = Combat();


	if (result == PlayerDefeated)
	{
		playersDefeated++;
		std::cout << "You have been defeated by : " << currentMonster << "!\n";
		
		std::cout << "\n\nGame Over! You have lost the game. How? \n";
		
		return;
	}

	else if (result == Escaped)
	{
		std::cout << "\n\nYou have escaped from : " << currentMonster << " !\n";
		
		return;
	}

	else if (result == MonsterDefeated)
	{
		monstersDefeated++;
		std::cout << "\n\nYou have defeated : " << currentMonster << " !\n";
		
		std::cout << "\n\nYou get " << monsterXP << " XP!\n";
		xp += monsterXP;
		Score += monsterXP;
		std::cout << "Your current score is: " << Score << "\n";
		

		while (xp >= nextlevel)
		{
			xp -= nextlevel;
			level++;
			
			nextlevel += 5;
			std::cout << "\n\nCongratulations! You leveled up to level " << level << " If you even care!\n";
			
			
		}
	}


}
CombatResults Combat() {
	while (health > 0 && monsterHP > 0) {

		CombatHUD();


		
		 int choice;
		std::cout << "\n";
		std::cout << "1. Attack\n";
		std::cout << "2. Block\n";
		std::cout << "3. I won't lie. Run for your life.\n";
		std::cout << "\n";
		std::cout << " >>\n";
		std::cin >> choice;



		int playerDamage = 8 + (level * 2);
		int monsterAttack = 8 + ( monsterLevel * 2);

		if (choice != 1 && choice != 2 && choice != 3 ) {
			cout << "Invalid. Please stop.";
			cin.clear();
		 cin.ignore(100000, '\n');
			continue;
		}

		
		else if (choice == 1) {
			std::cout << "You attempted to attack the " << currentMonster << " and look at that! you did " << playerDamage << std::endl;
			Sleep(1500);
			monsterHP -= playerDamage;
			if (monsterHP <= 0) {
				monsterHP = 0;
				return MonsterDefeated;
			}
			Sleep(1500);
			// Continue to monster's turn
		}

		std::cout << "\nThe monster charges at you!\n\n";
		Sleep(1500);
		DamagePlayer(monsterAttack);
		cout << "After being brutally mauled,, you suffer " << monsterAttack << " Damage! Ouch!\n\n";
		Sleep(1500);
		if (health <= 0) {
			return PlayerDefeated;
		}

		else if (choice == 2) {
			std::cout << "You decide to block. Sure, why not?\n\n";
			int i = rand() % 100 + 1;
			
			if (i <= 50) {
				std::cout << "Hooray! You blocked that attack! Who would've thought?\n\n";
				
				int heal = 4 + (level * 2);
				HealPlayer(heal);
				std::cout << "You regain " << heal << " health. You're welcome.\n\n";
				Sleep(1500);
				
			}
			else {
				std::cout << "\n\nWell. That went smoothly. You got brutally attacked for "  << "\n\n";
				DamagePlayer(monsterAttack);
				Sleep(1500);
			}
		}
		else if (choice == 3) {
			std::cout << "\n\nYou decide to run away. Kind of a cowardly move but I respect it.\n\n";
			
			int x = rand() % 100 + 1;
			if (x >= 50) {
				std::cout << " \n\nEscape successful.\n\n";
				Sleep(1500);
				int heal = 4 + (level * 2);
				HealPlayer(heal);
				std::cout << "You regain " << heal << " health.Your current health is " << health;
				Sleep(1000);
				return Escaped;
			}
			else {
				std::cout << "\n\nDidn't run fast enough buddy.\n\n";
				std::cout << "\nYou get fiercely mauled.\n\n";
				
				DamagePlayer(monsterAttack);
				Sleep(1500);
				if (health <= 0) {
					return PlayerDefeated;
				}
			}
		}
	}
	
	return PlayerDefeated;
}


void CombatHUD()
{
	Sleep(500);
	system("cls");
	Sleep(500);
	system("cls");

	std::cout << "----------------------------------- ";
	std::cout << "              \n FIGHT ";
	std::cout << "\n----------------------------------- ";



	std::cout << " \n\nMONSTER: " << currentMonster << "\n"
		<< "\n|========================|" << " MONSTER HEALTH : " << monsterHP << "\n"
		<< "\n\nMONSTER LEVEL: " << monsterLevel << "\n\n"

		"\n|========================|" << " PLAYER HEALTH : " << health 

		<< "\n\n|" << "MAX HEALTH :" << maxHealth
		<< " \n\nPLAYER LEVEL : " << level;
	std::cout << " \n-----------------------------------\n "

	<< " \n\nSCORE : " << Score;
	std::cout << " \n-----------------------------------\n\n ";



}


void CreateMonster()
{
	
	monsterLevel = (max(1, (rand() % 3) + level)); //ensures monsters never deal 0 damage
	monsterHP = 20 + (monsterLevel * 10);
	monsterXP = monsterHP;

}
