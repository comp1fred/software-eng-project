#ifndef ROOM_HPP 
#define ROOM_HPP


#include <iostream>
#include <string>
using namespace std;
#include "utilities.hpp"



struct Room {
	Room();
	Room(string name, string description);
	void SetNeighbors(Room* ptrNorth, Room* ptrSouth, Room* ptrEast, Room* ptrWest);
	void Setup(string name = " ", string description = " ");

	void OutputRoomInfo();
	void OutputNeighbors();


	string name;
	string description;
	Room* ptrNeighborNorth;
	Room* ptrNeighborSouth;
	Room* ptrNeighborEast;
	Room* ptrNeighborWest;
};
Room::Room() {
	Setup();
}
Room::Room(string name, string description)
{
	Setup(name, description);
}
inline void Room::SetNeighbors(Room* ptrNorth, Room* ptrSouth, Room* ptrEast, Room* ptrWest)
{
	this->ptrNeighborNorth = ptrNorth;
	this->ptrNeighborSouth = ptrSouth;
	this->ptrNeighborEast = ptrEast;
	this->ptrNeighborWest = ptrWest;
}
void Room::Setup(string name, string description)
{
	this->name = name;
	this->description = description;
	ptrNeighborNorth = nullptr;
	ptrNeighborSouth = nullptr;
	ptrNeighborEast = nullptr;
	ptrNeighborWest = nullptr;
}

void Room::OutputRoomInfo() {

	Menu::ClearScreen();
	Menu::Header(name);
	cout << "\t" << description << endl;
	OutputNeighbors();
	cout << endl << endl;

}
void Room::OutputNeighbors()
{ 
	cout << " you can go : " << endl;
	if (ptrNeighborNorth != nullptr) {
		cout << " (N)orth" << endl;
	}
	if (ptrNeighborSouth != nullptr) {
		cout << " (S)outh" << endl;
	}
	if (ptrNeighborEast != nullptr) {
		cout << " (E)ast" << endl;
	}
	if (ptrNeighborWest != nullptr) {
		cout << " (W)est" << endl;
	}
	cout << endl;
}
#endif

