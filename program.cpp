#include <iostream>
#include <string>
#include <vector>
#include <limits>
using namespace std;
#include "obstacles.h"
#include "program.hpp"
#include "rooms.hpp"
#include "utilities.hpp"
#include <fstream>







int CreateRoom(string name, string description);

string HandleUserInput();
Room* m_ptrCurrentRoom;
vector<unique_ptr<Room>> m_rooms;
bool n_done;
bool m_returnToMenu;
bool m_gameWon;
bool m_gameLost;
bool m_hasSavedGame = false;
bool m_hasLoadedGame = false;
extern int level;
extern int xp;
extern int health;
extern int maxHealth;
extern int nextlevel;
extern int monstersDefeated;
extern int playersDefeated;
extern int Score;



program::program() {
    m_ptrCurrentRoom = nullptr;
    n_done = false;
    m_returnToMenu = false;
    m_gameWon = false;
    m_gameLost = false;
    SetupRooms();
}

bool program::SaveGame()
{
    if (m_gameLost || m_gameWon || Isplayerdeadaf())
    {
        return false;
	}

    ofstream saveFile("Savegame.txt");

    if (!saveFile.is_open())
    {
        return false;
    }

    int currentRoomIndex = -1;

    for (int i = 0; i < static_cast<int>(m_rooms.size()); ++i)
    {
        if (m_rooms[i].get() == m_ptrCurrentRoom)
        {
            currentRoomIndex = i;
            break;
        }
    }

    if (currentRoomIndex == -1)
    {
        return false;
    }

    saveFile << "room=" << currentRoomIndex << endl;
    return saveFile.good();
}


bool program::LoadGame()
{
    std::ifstream saveFile("Savegame.txt");

    if (!saveFile.is_open())
    {
        return false;
    }

    int savedLevel = 0;
    int savedXp = 0;
    int savedNextLevel = 0;
    int savedHealth = 0;
    int savedMaxHealth = 0;
    int savedScore = 0;
    int savedMonstersDefeated = 0;
    int savedPlayersDefeated = 0;
    int savedRoomIndex = -1;
    std::string line;

    while (std::getline(saveFile, line))
    {
        const std::size_t separator = line.find('=');

        if (separator == std::string::npos)
        {
            continue;
        }

        const std::string keyphrase = line.substr(0, separator);
        const std::string value = line.substr(separator + 1);

        try
        {
            if (keyphrase == "room")
            {
                savedRoomIndex = std::stoi(value);
            }
            else if (keyphrase == "level")
            {
                savedLevel = std::stoi(value);
            }
            else if (keyphrase == "xp")
            {
                savedXp = std::stoi(value);
            }
            else if (keyphrase == "nextlevel")
            {
                savedNextLevel = std::stoi(value);
            }
            else if (keyphrase == "health")
            {
                savedHealth = std::stoi(value);
            }
            else if (keyphrase == "maxhealth")
            {
                savedMaxHealth = std::stoi(value);
            }
            else if (keyphrase == "score")
            {
                savedScore = std::stoi(value);
            }
            else if (keyphrase == "monstersdefeated")
            {
                savedMonstersDefeated = std::stoi(value);
            }
            else if (keyphrase == "playersdefeated")
            {
                savedPlayersDefeated = std::stoi(value);
			}

            
        }
        catch (const std::exception&)
        {
            return false;
        }
    }

    if (savedRoomIndex < 0 ||
        savedRoomIndex >= static_cast<int>(m_rooms.size()))
    {
        return false;
    }

    m_ptrCurrentRoom = m_rooms[savedRoomIndex].get();
    level = savedLevel;
    xp = savedXp;
    nextlevel = savedNextLevel;
    health = savedHealth;
    maxHealth = savedMaxHealth;
    Score = savedScore;
    monstersDefeated = savedMonstersDefeated;
    playersDefeated = savedPlayersDefeated;
    m_hasLoadedGame = true;

    return true;
}


void program::Run() {

    int menuChoice = 0;
    while (!n_done) {

        Menu::ClearScreen();

        Menu::Header("WELCOME TO THIS GAME : SO FAR NO VACATION. ");

        cout << "\n\nWELCOME PLAYER.\n\n";

        cout << "----------------------------------------------------------------\n";
        cout << "\nYou are a salaryman on his day off. Your name is John Work. Not that it matters. \n\n";
        cout << "Woken up in a strange building. \n\n";
        cout << "Find a way to leave, defeat enemies, the works.\n\n";
        cout << "----------------------------------------------------------------\n";

        cout << "1. Play the game\n";
        cout << "2. Instructions\n";
        cout << "3. Quit \n";
        cout << "4. Load\n";
        cout << "5. Save\n";


        cout << "Type the number of your choice and press ENTER : \n\n";
        cout << endl << ">> ";
        if (!(cin >> menuChoice)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "\n\nYou have made an invalid menu choice.\n\n";
            Menu::Pause();
            continue;
        }
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        system("cls");

        switch (menuChoice) {
        case 1:

            m_returnToMenu = false;
            m_gameWon = false;
            m_gameLost = false;

            if (!m_hasLoadedGame)
            {
                Obstacles();
            }

            m_hasLoadedGame = false;

            while (!n_done && !m_returnToMenu && !m_gameWon && !m_gameLost)
            {
                m_ptrCurrentRoom->OutputRoomInfo();

                string status = HandleUserInput();
                cout << "\n" << status << "\n\n";

                Menu::Pause();
            }
            if (m_gameWon)
            {
                cout << "Congratulations! You can finally leave this hellhole! Not me though. I'm stuck here for at least the next four years.\n";
                Menu::Pause();
            }
            else if (m_gameLost)
            {
                cout << "Game Over! You have lost the game. How? \n";
                Menu::Pause();
            }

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
            cout << "You can also type quit or q to quit this game. \n"
                << "You can also type menu or m to return to the main menu. \n";

            cout << "You defeat enemies by choosing between the options given to you. \n\n";
            Menu::Pause();

            break;

        case 3:
            cout << "You chose to quit the game. Sure, why not?\n";
            n_done = true;
            break;

        case 4:
			if (LoadGame())
           {
              cout << "Game loaded successfully.\n";
           }
            else
            {
               cout << "No valid save file was found.\n";
            }

            Menu::Pause();
           break;
        case 5:
           if (SaveGame())
           {
                cout << "Game was saved succesfully!\n\n";
            }
            else
            {
                cout << "The game could not be saved.\n";
            }

            Menu::Pause();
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
    m_rooms[StartingRoom]->SetNeighbors(m_rooms[Bathroom].get(),
        m_rooms[Exit].get(),
        m_rooms[Strangeroom].get(),
        m_rooms[kitchen].get());
    // this means that the player starts in the starting room and go north to the bathroom , south to the exit, east to the strange room and west to the kitchen

    m_rooms[Bathroom]->SetNeighbors(nullptr,
        m_rooms[StartingRoom].get(),
        m_rooms[Strangeroom].get(),
        m_rooms[kitchen].get());

    m_rooms[Strangeroom]->SetNeighbors(m_rooms[Bathroom].get(),
        m_rooms[Exit].get(),
        nullptr,
        m_rooms[StartingRoom].get());

    m_rooms[kitchen]->SetNeighbors(m_rooms[Bathroom].get(),
        m_rooms[Exit].get(),
        m_rooms[StartingRoom].get(),
        nullptr);

    m_rooms[Exit]->SetNeighbors(m_rooms[StartingRoom].get(),
        nullptr,
        nullptr,
        nullptr);




    m_ptrCurrentRoom = m_rooms[StartingRoom].get();

}

int CreateRoom(string name, string description)
{
    auto room = std::make_unique<Room>();
    room->Setup(name, description);
    m_rooms.push_back(std::move(room));
    return static_cast<int>(m_rooms.size()) - 1;
}

string HandleUserInput()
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

            EnterRoom();



            if (m_ptrCurrentRoom->name == "LIVING ROOM" && AllMonstersDefeated())
            {
                m_gameWon = true;
                status = "Get. Go on! Get out of here! You found the exit and defeated your enemies, didn't you?";
            }
            else if (Isplayerdeadaf())
            {
                m_gameLost = true;
                status = "You died. Now I'm kind of stuck with your rotting corpse. Gross.";
            }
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

            EnterRoom();
            if (m_ptrCurrentRoom->name == "LIVING ROOM" && AllMonstersDefeated())
            {
                m_gameWon = true;
                status = "Get. Go on! Get out of here! You found the exit didn't you?";
            }
            else if (Isplayerdeadaf())
            {
                m_gameLost = true;
                status = "You died. Now I'm kind of stuck with your rotting corpse. Gross";
            }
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

            EnterRoom();
            if (m_ptrCurrentRoom->name == "LIVING ROOM" && AllMonstersDefeated())
            {
                m_gameWon = true;
                status = "Get. Go on! Get out of here! You found the exit didn't you?";
            }
            else if (Isplayerdeadaf())
            {
                m_gameLost = true;
                status = "You died. Now I'm kind of stuck with your rotting corpse. Gross";
            }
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

            EnterRoom();
            if (m_ptrCurrentRoom->name == "LIVING ROOM" && AllMonstersDefeated())
            {
                m_gameWon = true;
                status = "Get. Go on! Get out of here! You found the exit didn't you?";
            }
            else if (Isplayerdeadaf())
            {
                m_gameLost = true;
                status = "You died. Now I'm kind of stuck with your rotting corpse. Gross";
            }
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
