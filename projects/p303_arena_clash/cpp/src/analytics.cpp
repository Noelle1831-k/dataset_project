#include "app.hpp"

using namespace std;

static string winnerOf(Store &st) {
    int red = st.teamScore("RED");
    int blue = st.teamScore("BLUE");
    if (red > blue) {
        return "RED";
    }
    if (blue > red) {
        return "BLUE";
    }
    return "DRAW";
}

vector<string> doStats(Store &st, const vector<string> &toks) {
    if (toks.size() != 1) {
        return vector<string>{err("ARGS")};
    }
    int red = st.teamScore("RED");
    int blue = st.teamScore("BLUE");
    int best = 0;
    for (size_t i = 0; i < st.fighters.size(); i += 1) {
        if (st.fighters[i].score > best) {
            best = st.fighters[i].score;
        }
    }
    return vector<string>{"STATS " + to_string(st.tick) + " " + to_string(st.aliveCount("RED"))
        + " " + to_string(st.aliveCount("BLUE")) + " " + to_string(st.redCaps) + " "
        + to_string(st.blueCaps) + " " + to_string(st.totalDmg) + " " + to_string(red) + " "
        + to_string(blue) + " " + winnerOf(st) + " " + to_string(best)};
}
