#pragma once
#include <iostream>



int obstacles();


void CombatHUD();

void CreateMonster();
void EnterRoom();
bool Isplayerdeadaf();
void HealPlayer(int amount);
void DamagePlayer(int amount);
int GetMonstersDefeated();
bool AllMonstersDefeated();
enum CombatResults {
MonsterDefeated
PlayerDefeated 
};

