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

// random number distributions
typedef std::uniform_int_distribution<uint32_t> IntDist32;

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
        std::cerr << e.what() << "\n";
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
    IntDist32 distIP(1, static_cast<uint32_t>((pow(2, 32) - 1)));

    // range for port numbers is number of port name strings
    IntDist32 distPorts(0, nPorts - 1);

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
    size_t portRequestCount = 0;
    size_t requestTotal = 0;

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
    // Method 1: union of uint32_t and array of uint8_t
    // (little endian processor specific, reverse array indexes for big endian)
    union bits32
    {
        uint32_t b32;
        uint8_t b8[4];

    } ipBits;

    ipBits.b32 = ipNumber;
    uint8_t b83 = ipBits.b8[3];
    uint8_t b82 = ipBits.b8[2];
    uint8_t b81 = ipBits.b8[1];
    uint8_t b80 = ipBits.b8[0];

    ipOctets = std::to_string(ipBits.b8[3]);
    ipOctets.append("." + std::to_string(ipBits.b8[2]));
    ipOctets.append("." + std::to_string(ipBits.b8[1]));
    ipOctets.append("." + std::to_string(ipBits.b8[0]));

    // Method 2: bit shift with modulus division (slower)
    // (variables make it easy to see what's happening)
    uint32_t s24 = (ipNumber >> 24);
    s24 %= 256;
    uint32_t s16 = (ipNumber >> 16);
    s16 %= 256;
    uint32_t s8 = (ipNumber >> 8);
    s8 %= 256;
    uint32_t s0 = (ipNumber);
    s0 %= 256;

    // don't need the variables
    ipOctets = std::to_string(ipNumber >> 24);
    ipOctets.append("." + std::to_string((ipNumber >> 16) % 256));
    ipOctets.append("." + std::to_string((ipNumber >> 8) % 256));
    ipOctets.append("." + std::to_string(ipNumber % 256));
}