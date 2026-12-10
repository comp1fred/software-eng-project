#ifndef ROOM_HPP 
#define ROOM_HPP


#include <iostream>
#include <string>
#include "utilities.hpp"


using namespace std;



enum Directions { //represents valid movement directions in the game, makes it more readable, enum represents a group of constants 
	NORTH = 1,
	WEST = 2,
	EAST = 4,
	SOUTH = 5
};

struct Room { // class structure,  represents a room in the game with its name and description and pointers to the neighboring rooms in each directions
	Room(); // creates an empty room 
	Room(string name, string description); // creates room with a name and a description
	void SetNeighbors(Room* ptrNorth, Room* ptrSouth, Room* ptrEast, Room* ptrWest); // function that sets the neighboring rooms for the current room we are in, takes pointers to the other rooms as parameters.
	void Setup(string name = " ", string description = " "); // sets room's name and dscription and initializes to nullptr (which means that it points to nothing)

	void OutputRoomInfo(); // clears screen and displays the name and description and the directions u can move in
	void OutputNeighbors(); // displays only connected rooms 
	bool CanGo(Directions direction);



	std::string name;
	std::string description;
	Room* ptrNeighborNorth;
	Room* ptrNeighborSouth;
	Room* ptrNeighborEast;
	Room* ptrNeighborWest;
};
inline Room::Room() {
	Setup();
}
inline Room::Room(string name, string description)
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
inline void Room::Setup(string name, string description)
{
	this->name = name;
	this->description = description;
	ptrNeighborNorth = nullptr;
	ptrNeighborSouth = nullptr;
	ptrNeighborEast = nullptr;
	ptrNeighborWest = nullptr;
}

inline void Room::OutputRoomInfo() {


	Menu::ClearScreen();
	Menu::Header(name);
	std::cout << "\t" << description << endl;
	OutputNeighbors();
	std::cout << endl << endl;

}
inline void Room::OutputNeighbors()
{
	std::cout << "        You can go : " << endl;
	if (ptrNeighborNorth != nullptr) {
		std::cout << "          (N)ORTH" << endl;
	}
	if (ptrNeighborSouth != nullptr) {
		std::cout << "          (S)OUTH" << endl;
	}
	if (ptrNeighborEast != nullptr) {
		std::cout << "          (E)AST" << endl;
	}
	if (ptrNeighborWest != nullptr) {
		std::cout << "          (W)EST" << endl;
	}
	std::cout << endl;
}
inline bool Room::CanGo(Directions direction)
{
	if (direction == NORTH && ptrNeighborNorth != nullptr) {
		return true;
	}
	else if (direction == SOUTH && ptrNeighborSouth != nullptr) {
		return true;
	}
	else if (direction == EAST && ptrNeighborEast != nullptr) {
		return true;
	}
	else if (direction == WEST && ptrNeighborWest != nullptr) {
		return true;

	}
	else {
		return false;
	}
}
#endif











