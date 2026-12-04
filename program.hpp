#ifndef PROGRAM_HPP
#define PROGRAM_HPP
#include <iostream>
#include <string>
#include <vector>
#include <limits>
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
    bool m_returnToMenu; 
};

program::program() {
    m_ptrCurrentRoom = nullptr;
    n_done = false;
    m_returnToMenu = false;
    SetupRooms();
}

void program::Run() {

    int menuChoice = 0;
    while (!n_done ) {

        Menu::ClearScreen();

        Menu::Header("Welcome to this Game. So far no vacation.");

        cout << "   Welcome Player.\n\n";

        cout << "|----------------------------------------------------------------|\n\n";
        cout << "You are a salaryman on his day off. Your name is John Work. Not that it matters. \n\n";
        cout << "Woken up in a strange mannor. \n\n";
        cout << "Find a way to leave, defeat enemies, the works.\n\n";
        cout << "|----------------------------------------------------------------|\n\n";

        cout << "1. Play the game\n\n";
        cout << "2. Instructions\n\n";
        cout << "3. Quit \n\n";
        cout << "4. Load\n\n";
        cout << "5. Save \n\n";


        cout << "Type the number of your choice and press ENTER : \n\n";
        cout << endl << ">> ";
        cin >> menuChoice;
        cin.get();
        system("cls");

        switch (menuChoice) {
        case 1:
            while (!n_done)
            {
                m_ptrCurrentRoom->OutputRoomInfo();
                string status = HandleUserInput();
                cout << "\n" << status << "\n\n" << endl;
                Menu::Pause();
            }

            cout << "You chose to play the game. Wise guy\n";

            cin.get();
            Menu::Pause();
            break;

        case 2:
            cout << "You chose to view the instructions. That would be for the better.\n \n";
            Menu::ClearScreen();
            Menu::Header("Here are your beloved instructions. ");
            cout << "You can move by entering one of these directions :\n";
            cout << "North or n.\n";
            cout << "South or s.\n";
            cout << "East or e.\n";
            cout << "West or w.\n";
            cout << "You can also type quit or q to quit this game. \n";
            Menu::Pause();

            break;

        case 3:
            cout << "You chose to quit the game. Sure, why not?\n";
            n_done = true;
            break;

        case 4:
            cout << "You chose to load the game.I guess. \n";
            cout << "code statements to load game go here";
            cin.get();
            break;

        case 5:
            cout << "You chose to save the game. probably a good choice! \n";
            cout << "code statements to save game go here";
            cin.get();
            break;

        default:
            system("cls");
            cout << "\n\nYou have made an invalid menu choice.\n\n";
            cin.get();
            break;
        }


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

    if (stringUtil::ToLower(userInput) == "menu" || stringUtil::ToLower(userInput) == "back" || stringUtil::ToLower(userInput) == "m")
        {
        m_returnToMenu = true;
        return "Returning to the main menu.";
    }
    else if (stringUtil::ToLower(userInput) == "quit" || stringUtil::ToLower(userInput) == "q")
    {
        n_done = true;
        return "Goodbye.";
    }
	
    // hacking the mainframe andddddd we are in




   else if (stringUtil::ToLower(userInput) == "north" || stringUtil::ToLower(userInput) == "n")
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









#endif
