#ifndef PROGRAM-HPP
#define PROGRAM_HPP
#include <iostream>
#include <string>
#include <vector>
using namespace std;
#include "rooms.hpp"
#include "utilities.hpp"

class program 
{
    public:
        program();
        void Run();

    private:
        void SetupRooms();
        int CreateRoom(string name, string description);
        Room* m_ptrCurrentRoom;
        vector<Room*> m_rooms;
        bool n_done;
};

program::program() {
    m_ptrCurrentRoom = nullptr;
    n_done = false;
    SetupRooms();
}

void program::Run() {
    string userInput;

    while (!n_done) {
        m_ptrCurrentRoom->OutputRoomInfo();

        userInput = Menu::GetStringLine("Where do you wish to go?");

    }
}

void program::SetupRooms()
{
    int StartingRoom = CreateRoom("cave entrance", "ahead of you is hellfire");
    int Bed = CreateRoom("bedroom", " there is a bed and nightlight. this is a bedroom. ");
    int Exit = CreateRoom("Exit", "you see a door that looks like another trap.");

	// m_rooms[1].Setup("bedroom", " there is a bed and nightlight. this is a bedroom. ")


    m_rooms[StartingRoom]->SetNeighbors(
        nullptr, 
        m_rooms[Exit], 
        m_rooms[Bed], 
        nullptr
    );

    m_ptrCurrentRoom = m_rooms[StartingRoom];
}

int program::CreateRoom(string name, string description)
{
    Room* room = new Room;
    room->Setup(name, description);
    m_rooms.push_back(room);
    return static_cast<int>(m_rooms.size()) - 1;
}
#endif
