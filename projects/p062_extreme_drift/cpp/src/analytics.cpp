#include "app.hpp"

namespace drift {

std::string statsLine(const Session &session) {
    const int runCount = static_cast<int>(session.runs.size());
    long long total = 0;
    for (const Run &run : session.runs) {
        total += run.score;
    }
    long long average = 0;
    if (runCount > 0) {
        average = total / runCount;
    }
    const std::pair<std::string, long long> leader = sessionLeader(session);
    const std::string name = leader.first.empty() ? "-" : leader.first;
    return "STATS cars=" + std::to_string(session.cars.size())
        + " runs=" + std::to_string(runCount)
        + " total=" + std::to_string(total)
        + " avg=" + std::to_string(average)
        + " best=" + std::to_string(leader.second)
        + " leader=" + name;
}

}  // namespace drift
