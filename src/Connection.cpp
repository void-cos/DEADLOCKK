#include "Connection.hpp"
#include <stdexcept>

using namespace std;

namespace deadlock {

Connection::Connection(string from, string to, double cost,
                       bool enabled, string restriction)
    : from_(move(from)),
      to_(move(to)),
      cost_(cost),
      enabled_(enabled),
      restriction_(move(restriction))
{
    if (from_.empty() || to_.empty())
        throw invalid_argument("Connection endpoints must be non-empty");
    if (cost_ < 0.0)
        throw invalid_argument("Connection cost must be >= 0 (Dijkstra precondition)");
}

} 