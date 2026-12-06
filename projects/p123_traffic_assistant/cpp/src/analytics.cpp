#include "app.hpp"

using namespace std;

static const long long CONGESTED_FLOW = 7000;

string networkStats(const State &state) {
    vector<Road> rows = sortedRoads(state);
    if (rows.empty()) {
        return "STATS 0 0 0 0 0 -";
    }
    long long totalFlow = 0;
    long long totalAccidents = 0;
    long long totalQuality = 0;
    long long congested = 0;
    string busiestId = rows[0].id;
    long long busiestFlow = rows[0].flow;
    for (const Road &road : rows) {
        totalFlow += road.flow;
        totalAccidents += road.accident;
        totalQuality += road.quality;
        if (road.flow >= CONGESTED_FLOW) {
            congested += 1;
        }
        if (road.flow > busiestFlow) {
            busiestFlow = road.flow;
            busiestId = road.id;
        }
    }
    long long average = totalQuality / static_cast<long long>(rows.size());
    return "STATS " + to_string(rows.size()) + " " + to_string(totalFlow) + " " +
           to_string(totalAccidents) + " " + to_string(average) + " " +
           to_string(congested) + " " + busiestId;
}

vector<string> commandStats(State &state, const vector<string> &args) {
    if (!args.empty()) {
        return vector<string>{"ERR ARGS"};
    }
    return vector<string>{networkStats(state)};
}
