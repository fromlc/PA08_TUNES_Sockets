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
// type definitions
//------------------------------------------------------------------------------
typedef std::map<int, std::queue<uint32_t>> RequestMap;

//------------------------------------------------------------------------------
// local function prototypes
//------------------------------------------------------------------------------
uint32_t getRequestCount(char* countStr);
void generateRequests(RequestMap& reqMap, uint32_t nPorts, uint32_t nReqs);
void displaySummary(RequestMap& reqMap);

//------------------------------------------------------------------------------
// entry point
//------------------------------------------------------------------------------
int main(int argc, char* argv[])
{
    // set for command line number of requests if available
    uint32_t numRequests = argc > 1
        ? getRequestCount(argv[1])
        : NUM_REQUESTS;

    // map port names to request queues
    std::map<int, std::queue<uint32_t>> requestMap;

    // number of server ports is number of port names
    uint32_t portCount = sizeof(g_portNames) / sizeof(std::string);

    generateRequests(requestMap, portCount, numRequests);

    displaySummary(requestMap);

    //std::cin.get();
    return 0;
}

//------------------------------------------------------------------------------
// returns number of requests to generate
//------------------------------------------------------------------------------
uint32_t getRequestCount(char* countStr)
{
    try
    {
        // stoi() throws invalid_argument exception on bad number
        return static_cast<uint32_t>(std::stoi(countStr));

    }
    catch (std::invalid_argument& e)
    {
        //std::cerr << e.what() << "\n";
        std::cerr << "Invalid number, using default value "
            << NUM_REQUESTS << "\n";

        return NUM_REQUESTS;
    }
}

//------------------------------------------------------------------------------
// returns number of requests to generate
//------------------------------------------------------------------------------
void generateRequests(RequestMap& reqMap, uint32_t nPorts, uint32_t nReqs)
{
    // declare and seed non-deterministic random number generators
    std::random_device rd;
    std::mt19937 gen(rd());

    // range for unsigned random numbers is full IP address space except 0
    //uint32_t max = pow(2, 32) - 1;
    std::uniform_int_distribution<uint32_t> distIPAddress(1, (pow(2, 32) - 1));

    std::uniform_int_distribution<uint32_t> distPortNum(0, nPorts - 1);

    for (uint32_t i = 0; i < nReqs; i++)
    {
        // generate request (random IP address)
        uint32_t requestIPAdress = distIPAddress(gen);

        // store request to random port queue
        uint32_t assignedPortNum = distPortNum(gen);
        reqMap[assignedPortNum].push(requestIPAdress);
    }
}

//------------------------------------------------------------------------------
// displays number of waiting requests for each port
//------------------------------------------------------------------------------
void displaySummary(RequestMap& reqMap)
{
    // display number of map keys
    std::cout << "\n" << serverName << " has " << reqMap.size() << " ports.\n";

    // count total requests
    unsigned portRequestCount = 0;
    unsigned requestTotal = 0;

    // display number of waiting requests in each port queue
    for (auto& kv : reqMap)
    {
        portRequestCount = kv.second.size();
        std::cout << "Port " << g_portNames[kv.first] << " has "
            << portRequestCount << " requests waiting.\n";

        requestTotal += portRequestCount;
    }

    std::cout << "Total requests: " << requestTotal << ".\n";
}