//------------------------------------------------------------------------------
// PA08_TUNES_Sockets.cpp
//------------------------------------------------------------------------------
#include <cmath>
#include <cstdint>
#include <iostream>
#include <map>
#include <queue>
#include <random>
#include <string>

//------------------------------------------------------------------------------
// constants
//------------------------------------------------------------------------------
constexpr unsigned int NUM_ITERATIONS = 1000;

static const std::string serverName = "TUNES";
static const std::string g_portNames[] =
{ "TUNES_1"
, "TUNES_2"
, "TUNES_3"
, "TUNES_4"
, "TUNES_5"
};

//------------------------------------------------------------------------------
// entry point
//------------------------------------------------------------------------------
int main()
{
    // declare and seed non-deterministic random number generators
    std::random_device rdIPAddress;
    std::mt19937 genIPAddress(rdIPAddress());

    // range for unsigned random numbers is full IP address space except 0
    std::uniform_int_distribution<uint32_t> distIPAddress(1, (pow(2, 32) - 1));

    std::random_device rdPortNum;
    std::mt19937 genPortNum(rdPortNum());

    // number of server ports is number of port names
    unsigned portCount = sizeof(g_portNames) / sizeof(std::string);

    std::uniform_int_distribution<unsigned> distPortNum(0, portCount - 1);

    // map port names to request queues
    std::map<int, std::queue<unsigned>> requestMap;

    for (int i = 0; i < NUM_ITERATIONS; i++)
    {
        // generate request (random IP address)
        uint32_t requestIPAdress = distIPAddress(genIPAddress);

        // store request to random port queue
        unsigned assignedPortNum = distPortNum(genPortNum);
        requestMap[assignedPortNum].push(requestIPAdress);
    }

    std::cout << serverName << "has " << portCount << " ports.\n";

    // count total requests
    unsigned portRequestCount = 0;
    unsigned requestTotal = 0;

    for (int i = 0; i < portCount; i++)
    {
        portRequestCount = requestMap[i].size();
        std::cout << "Port " << g_portNames[i] << " has " << portRequestCount
            << " requests waiting.\n";

        requestTotal += portRequestCount;
    }

    std::cout << "Total requests: " << requestTotal << ".\n";
    return 0;
}
