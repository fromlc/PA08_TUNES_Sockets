//------------------------------------------------------------------------------
// PA08_TUNES_Sockets.cpp
//------------------------------------------------------------------------------
#include <cmath>
#include <cstdint>
#include <iostream>
#include <map>
#include <queue>
#include <random>
#include <set>
#include <stdexcept>
#include <string>

//------------------------------------------------------------------------------
// constants
//------------------------------------------------------------------------------
constexpr unsigned int NUM_REQUESTS = 1000;

//------------------------------------------------------------------------------
// globals
//------------------------------------------------------------------------------
namespace g
{
    static const std::string serverName = "TUNES";

    static const std::string portNames[] =
    { "TUNES_1"
    , "TUNES_2"
    , "TUNES_3"
    , "TUNES_4"
    , "TUNES_5"
    };
}

//------------------------------------------------------------------------------
// type definitions
//------------------------------------------------------------------------------
// map each g::portName index to a request queue
typedef std::map<int, std::queue<uint32_t>> RequestMap;

//------------------------------------------------------------------------------
// local function prototypes
//------------------------------------------------------------------------------
uint32_t getRequestCount(char* countStr);
void generateRequests(RequestMap& reqMap, uint32_t nPorts, uint32_t nReqs);
void displaySummary(RequestMap& reqMap);
void getIPOctets(uint32_t ipNumber, std::string& ipOctets);

//------------------------------------------------------------------------------
// entry point
//------------------------------------------------------------------------------
int main(int argc, char* argv[])
{
    // set command line number of requests if available
    uint32_t numRequests = argc > 1
        ? getRequestCount(argv[1])
        : NUM_REQUESTS;

    // maps port numbers to request queues
    RequestMap requestMap;

    // number of server ports is number of port names
    generateRequests(requestMap
                     , sizeof(g::portNames) / sizeof(std::string)
                     , numRequests);

    displaySummary(requestMap);

    //std::cin.get();
    return 0;
}

//------------------------------------------------------------------------------
// returns number of requests to generate based on passed command line arg
//------------------------------------------------------------------------------
uint32_t getRequestCount(char* countStr)
{
    try
    {
        // stoi() throws invalid_argument exception on bad number
        return static_cast<uint32_t>(abs(std::stoi(countStr)));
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
// - generates nReqs unique simulated server requests
// - requests are random IP addresses (except 0)
// - queues each request in one of nPorts queues
// - reqMap maps port number to request queue
//------------------------------------------------------------------------------
void generateRequests(RequestMap& reqMap, uint32_t nPorts, uint32_t nReqs)
{
    // declare and seed non-deterministic random number generators
    std::random_device rd;
    std::mt19937 mt(rd());

    //uint32_t max = pow(2, 32) - 1;
    std::uniform_int_distribution<uint32_t> distIP(1, (pow(2, 32) - 1));

    // range for port numbers is number of port name strings
    std::uniform_int_distribution<uint32_t> distPorts(0, nPorts - 1);

    for (uint32_t i = 0; i < nReqs; i++)
    {
        uint32_t requestIPAdress;
        std::set<uint32_t> ipUnique;

        // generate unique request (random IP address)
        do
            requestIPAdress = distIP(mt);

        // std::set.insert() returns key-value pair { first, second }
        // second will be false on duplicate insertion attempt
        while (!ipUnique.insert(requestIPAdress).second);

        // store request to random port queue
        uint32_t assignedPortNum = distPorts(mt);
        reqMap[assignedPortNum].push(requestIPAdress);

        std::string ipOctets;
        getIPOctets(requestIPAdress, ipOctets);
        std::cout << ipOctets << "\n";
    }
}

//------------------------------------------------------------------------------
// displays number of waiting requests for each port
//------------------------------------------------------------------------------
void displaySummary(RequestMap& reqMap)
{
    // display number of map keys
    std::cout << "\n" << g::serverName << " has " << reqMap.size() << " ports.\n";

    // count total requests
    unsigned portRequestCount = 0;
    unsigned requestTotal = 0;

    // display number of waiting requests in each port queue
    for (auto& kv : reqMap)
    {
        portRequestCount = kv.second.size();
        std::cout << "Port " << g::portNames[kv.first] << " has "
            << portRequestCount << " requests waiting.\n";

        requestTotal += portRequestCount;
    }

    std::cout << "Total requests: " << requestTotal << ".\n";
}

//------------------------------------------------------------------------------
// converts 32 bit unsigned number to dotted octets IP address format
//------------------------------------------------------------------------------
void getIPOctets(uint32_t ipNumber, std::string& ipOctets)
{
    ipOctets = std::to_string(ipNumber >> 24);
    ipOctets.append("." + std::to_string((ipNumber >> 16) % 256));
    ipOctets.append("." + std::to_string((ipNumber >> 8) % 256));
    ipOctets.append("." + std::to_string(ipNumber % 256));
}