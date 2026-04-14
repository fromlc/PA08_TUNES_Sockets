//------------------------------------------------------------------------------
// PA08_TUNES_Sockets.cpp
//------------------------------------------------------------------------------
#include <cstdlib>
#include <ctime>
#include <iostream>
#include <map>
#include <queue>
#include <string>

//------------------------------------------------------------------------------
// constants
//------------------------------------------------------------------------------
constexpr unsigned int NUM_PORTS = 5;
constexpr unsigned int NUM_ITERATIONS = 1000;

//------------------------------------------------------------------------------
// entry point
//------------------------------------------------------------------------------
int main()
{
    const std::string portNames[] =
    { "TUNES_1"
    , "TUNES_2"
    , "TUNES_3"
    , "TUNES_4"
    , "TUNES_5"
    };

    srand(static_cast<unsigned int>(time(0)));

    std::map<std::string, std::queue<unsigned int>> requestMap;

    for (int i = 0; i < NUM_ITERATIONS; i++)
    {
        unsigned int assignedPortNum = rand() % NUM_PORTS + 1;

    }

    std::cout << "Hello World!\n";



}
