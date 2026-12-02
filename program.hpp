#ifndef PROGRAM_HPP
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
    string HandleUserInput();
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
    string status = "";

    while (!n_done) {
        m_ptrCurrentRoom->OutputRoomInfo();

        status = HandleUserInput();
        cout << "\n" << status << "\n\n" << endl;
        Menu::Pause();
        // you can just copy past for south, east , west but that will make it clunky in the code so we'll make a function instead
    }
}



void program::SetupRooms()
{
    int StartingRoom = CreateRoom("Strange Bedroom", "the ceiling is popcorn.");
    int Bathroom = CreateRoom("BATHROOM", "There is a toilet and a shower.");
    int Exit = CreateRoom("LIVING ROOM", "You see a door that looks like an exit. you sigh of contentment.");
    int Strangeroom = CreateRoom("STRANGE ROOM", "You see a chair and the bedroom moose.");
    int kitchen = CreateRoom("KITCHEN", "You see a kitchen.");

	// m_rooms[1].Setup("bedroom", " there is a bed and nightlight. this is a bedroom. On the nightstand there is a moose. ")
    // m_rooms[2].Setup("kitchen", " there is a bed and nightlight. this is a bedroom. ")
    // m_rooms[3].Setup("bathroom", " there is a bed and nightlight. this is a bedroom. ")
    // m_rooms[4].Setup("strange room", " there is only a chair and very sturdy ceileing fan. ")
    // m_rooms[5].Setup("living room", " there is a bed and nightlight. this is a bedroom. ")

    // north, south, east andd, west
    m_rooms[StartingRoom]->SetNeighbors(m_rooms[Bathroom] , m_rooms[Exit], m_rooms[Strangeroom], m_rooms[kitchen] );
    // this means that the player starts in the starting room and go north to the bathroom , south to the exit, east to the strange room and west to the kitchen
    
	m_rooms[Bathroom]->SetNeighbors(nullptr, m_rooms[StartingRoom], m_rooms[Strangeroom], m_rooms[kitchen]);

	m_rooms[Strangeroom]->SetNeighbors(m_rooms[Bathroom], m_rooms[Exit], nullptr, m_rooms[StartingRoom]);

	m_rooms[kitchen]->SetNeighbors(m_rooms[Bathroom], m_rooms[Exit], m_rooms[StartingRoom], nullptr );

    m_rooms[Exit]->SetNeighbors( m_rooms[StartingRoom], nullptr, nullptr, nullptr);
    
    


    m_ptrCurrentRoom = m_rooms[StartingRoom];
    Menu::Pause();
}

int program::CreateRoom(string name, string description)
{
    Room* room = new Room;
    room->Setup(name, description);
    m_rooms.push_back(room);
    return m_rooms.size() - 1;
}

string program::HandleUserInput()
{
    string status = "";

    string  userInput = Menu::GetStringLine("Where do you wish to go?");

    if (stringUtil::ToLower(userInput) == "north" || stringUtil::ToLower(userInput) == "n")
    {
        if (m_ptrCurrentRoom->CanGo(NORTH))
        {
            status = "Great you went north. Good luck with that.";
            m_ptrCurrentRoom = m_ptrCurrentRoom->ptrNeighborNorth;
            
        }
        else
        {
             status = "Wrong way buddy. You're just running into walls at this point.";
           
        }
    }
    else if (stringUtil::ToLower(userInput) == "south" || stringUtil::ToLower(userInput) == "s")
    {
        if (m_ptrCurrentRoom->CanGo(SOUTH))
        {
            status = "South is it? sure let's go with that.";
            m_ptrCurrentRoom = m_ptrCurrentRoom->ptrNeighborSouth;
            
        }
        else
        {
           status = "Nuh uh uh, cant do that buddy.";
            
        }
    }
    else if (stringUtil::ToLower(userInput) == "east" || stringUtil::ToLower(userInput) == "e")
    {
        if (m_ptrCurrentRoom->CanGo(EAST))
        {
            status = "Going east sure is a choice. Not like I care.";
            m_ptrCurrentRoom = m_ptrCurrentRoom->ptrNeighborEast;
            
        }
        else
        {
             status = "Not possible.";
            
        }
    }
    else if (stringUtil::ToLower(userInput) == "west" || stringUtil::ToLower(userInput) == "w")
    {
        if (m_ptrCurrentRoom->CanGo(WEST))
        {
            status = "Sure took your time to pick the most basic direction. West you go then.";
            m_ptrCurrentRoom = m_ptrCurrentRoom->ptrNeighborWest;

        }
        else
        {
            status = "You just can't go that way. there is nothing there. ";

        }
    }

    else 
    {
        status = "Unknown command.";
  
    }
    return status;
}

  // this counts as duplicate code and i couldve coded this to be better










#endif
