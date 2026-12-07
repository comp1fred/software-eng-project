#pragma once
#include <iostream>

enum CombatResults {
	MonsterDefeated,
	PlayerDefeated
};

void Obstacles();


void CombatHUD();
CombatResults Combat();


void CreateMonster();
void EnterRoom();
bool Isplayerdeadaf();
void HealPlayer(int amount);
void DamagePlayer(int amount);
int GetMonstersDefeated();
bool AllMonstersDefeated();
