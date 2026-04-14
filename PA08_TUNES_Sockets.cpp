//------------------------------------------------------------------------------
// PA08_TUNES_Sockets.cpp
//------------------------------------------------------------------------------
#include <cmath>
#include <cstdint>
#include <cstdlib>
#include <iostream>
#include <map>
#include <queue>
#include <random>
#include <string>

//------------------------------------------------------------------------------
// constants
//------------------------------------------------------------------------------
constexpr unsigned int NUM_ITERATIONS = 1000;

//------------------------------------------------------------------------------
// entry point
//------------------------------------------------------------------------------
int main()
{
    // declare and seed non-deterministic random number generators
    std::random_device rdIPAddress;
    std::mt19937 genIPAddress(rdIPAddress());

    // range for unsigned random numbers is full IP address space except 0
    std::uniform_int_distribution<uint32_t> dist(1, (pow(2, 32) - 1));

    const std::string portNames[] =
    { "TUNES_1"
    , "TUNES_2"
    , "TUNES_3"
    , "TUNES_4"
    , "TUNES_5"
    };

    // map port names to request queues
    std::map<int, std::queue<unsigned>> requestMap;

    // number of server ports is number of port names
    unsigned portCount = sizeof(portNames) / sizeof(std::string);

    for (int i = 0; i < NUM_ITERATIONS; i++)
    {
        // generate request (random IP address)
        uint32_t requestIPAdress = dist(genIPAddress);

        // store request to random port queue
        unsigned assignedPortNum = rand() % portCount;
        requestMap[assignedPortNum].push(requestIPAdress);
    }

    for (int i = 0; i < portCount; i++)
    {
        std::cout << portNames[i] << " " << requestMap[i].size() << "\n";
    }

    return 0;
}
