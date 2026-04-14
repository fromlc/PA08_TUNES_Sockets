//------------------------------------------------------------------------------
// PA08_TUNES_Sockets.cpp
//------------------------------------------------------------------------------
#include <cmath>
#include <cstdint>
#include <iostream>
#include <map>
#include <queue>
#include <random>
#include <stdexcept>
#include <string>

//------------------------------------------------------------------------------
// constants
//------------------------------------------------------------------------------
constexpr unsigned int NUM_REQUESTS = 1000;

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
int main(int argc, char* argv[])
{
    // declare and seed non-deterministic random number generators
    std::random_device rd;
    std::mt19937 gen(rd());

    // range for unsigned random numbers is full IP address space except 0
    //uint32_t max = pow(2, 32) - 1;
    std::uniform_int_distribution<uint32_t> distIPAddress(1, (pow(2, 32) - 1));

    // number of server ports is number of port names
    uint32_t portCount = sizeof(g_portNames) / sizeof(std::string);

    std::uniform_int_distribution<uint32_t> distPortNum(0, portCount - 1);

    // map port names to request queues
    std::map<int, std::queue<uint32_t>> requestMap;

    // check for command line number of requests
    uint32_t numRequests = NUM_REQUESTS;
    if (argc > 1)
    {
        try
        {
            // throws invalid_argument exception on bad number
            numRequests = static_cast<uint32_t>(std::stoi(argv[1]));

        }
        catch (std::invalid_argument& e)
        {
            std::cerr << e.what() << "\n";
        }
    }

    for (uint32_t i = 0; i < numRequests; i++)
    {
        // generate request (random IP address)
        uint32_t requestIPAdress = distIPAddress(gen);

        // store request to random port queue
        uint32_t assignedPortNum = distPortNum(gen);
        requestMap[assignedPortNum].push(requestIPAdress);
    }

    std::cout << serverName << " has " << portCount << " ports.\n";

    // count total requests
    unsigned portRequestCount = 0;
    unsigned requestTotal = 0;

    // display number of waiting requests for each port
    for (uint32_t i = 0; i < portCount; i++)
    {
        portRequestCount = requestMap[i].size();
        std::cout << "Port " << g_portNames[i] << " has " << portRequestCount
            << " requests waiting.\n";

        requestTotal += portRequestCount;
    }

    std::cout << "Total requests: " << requestTotal << ".\n";
    //std::cin.get();

    return 0;
}
