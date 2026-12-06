#include "app.hpp"

#include <algorithm>

using namespace std;

static bool rankCompare(const Player &a, const Player &b) {
    if (a.pts != b.pts) {
        return a.pts > b.pts;
    }
    if (a.fouls != b.fouls) {
        return a.fouls < b.fouls;
    }
    return a.name < b.name;
}

vector<string> rankLines(const Match &match, const string &text) {
    int limit = 0;
    if (!parseIntStrict(text, 1, 32, limit)) {
        return {"ERR ARGS"};
    }
    vector<Player> ordered = match.players;
    sort(ordered.begin(), ordered.end(), rankCompare);
    int count = limit < static_cast<int>(ordered.size()) ? limit : static_cast<int>(ordered.size());
    vector<string> lines;
    lines.push_back("RANK " + to_string(count));
    for (int i = 0; i < count; i++) {
        const Player &player = ordered[i];
        lines.push_back(to_string(i + 1) + " " + player.name +
                        " pts=" + to_string(player.pts) +
                        " fouls=" + to_string(player.fouls));
    }
    lines.push_back("END");
    return lines;
}
