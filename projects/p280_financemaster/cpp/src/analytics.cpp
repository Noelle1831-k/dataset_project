#include "app.hpp"

using namespace std;

ll netTotal(const State &state) {
    return state.totalRev - state.totalOpex;
}

ll medianNet(const State &state) {
    if (state.nets.empty()) {
        return 0;
    }
    vector<ll> ordered = state.nets;
    sort(ordered.begin(), ordered.end());
    size_t index = (ordered.size() - 1) / 2;
    return ordered[index];
}

ll runwayTicks(const State &state) {
    ll burn = tickOpex(state) - tickRevenue(state);
    if (burn <= 0) {
        return 9999;
    }
    if (state.cash <= 0) {
        return 0;
    }
    return state.cash / burn;
}

vector<string> statsLines(const State &state) {
    ll net = netTotal(state);
    ll average = state.ticks > 0 ? truncDiv(net, state.ticks) : 0;
    vector<string> lines;
    lines.push_back("STATS " + to_string(state.ticks));
    lines.push_back("REVENUE " + to_string(state.totalRev));
    lines.push_back("OPEX " + to_string(state.totalOpex));
    lines.push_back("INVESTED " + to_string(state.invested));
    lines.push_back("NET " + to_string(net));
    lines.push_back("AVG " + to_string(average));
    lines.push_back("MEDIAN " + to_string(medianNet(state)));
    lines.push_back("BEST " + to_string(state.best));
    lines.push_back("WORST " + to_string(state.worst));
    lines.push_back("CASH " + to_string(state.cash));
    lines.push_back("RUNWAY " + to_string(runwayTicks(state)));
    return lines;
}

ll valuationOf(const State &state) {
    ll levelSum = 0;
    for (int code = 0; code < DEPT_COUNT; code += 1) {
        levelSum += state.levels[code];
    }
    return state.cash + netTotal(state) * 4 + levelSum * 250000;
}

string gradeFor(ll valuation) {
    if (valuation >= 10000000) {
        return "AAA";
    }
    if (valuation >= 4000000) {
        return "AA";
    }
    if (valuation >= 1000000) {
        return "A";
    }
    if (valuation >= 0) {
        return "BBB";
    }
    if (valuation >= -5000000) {
        return "B";
    }
    return "C";
}

vector<string> evalLines(const State &state) {
    ll valuation = valuationOf(state);
    return vector<string>{"EVAL " + to_string(valuation) + " " + gradeFor(valuation)};
}
