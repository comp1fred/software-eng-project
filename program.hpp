//header file 
#ifndef PROGRAM_HPP
#define PROGRAM_HPP
#include <iostream>
class program // base class
{
public:
    program(); //simple interface
    void Run();

private:
    void SetupRooms();
    bool SaveGame();
    bool LoadGame();
 
};
#endif
