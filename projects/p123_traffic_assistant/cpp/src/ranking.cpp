#include "app.hpp"

#include <algorithm>

using namespace std;

long long congestionScore(const Road &road) {
    return road.flow * 2 + road.accident * 500 + (10000 - road.quality);
}

vector<Road> rankedRoads(const State &state) {
    vector<Road> rows = sortedRoads(state);
    sort(rows.begin(), rows.end(), [](const Road &left, const Road &right) {
        long long leftScore = congestionScore(left);
        long long rightScore = congestionScore(right);
        if (leftScore != rightScore) {
            return leftScore > rightScore;
        }
        return left.id < right.id;
    });
    return rows;
}

vector<string> commandTop(State &state, const vector<string> &args) {
    if (!exactArgs(args, 1)) {
        return vector<string>{"ERR ARGS"};
    }
    long long limit = 0;
    if (!parseInteger(args[0], limit)) {
        return vector<string>{"ERR NUM"};
    }
    if (limit < 1 || limit > 50) {
        return vector<string>{"ERR RANGE"};
    }
    vector<string> output;
    vector<Road> rows = rankedRoads(state);
    for (size_t index = 0; index < rows.size() && static_cast<long long>(index) < limit;
         index += 1) {
        output.push_back("RANK " + to_string(index + 1) + " " + rows[index].id + " " +
                         to_string(congestionScore(rows[index])));
    }
    output.push_back("END");
    return output;
}
