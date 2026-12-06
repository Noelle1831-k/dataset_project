#include "app.hpp"

using namespace std;

int skill_mean(const vector<Player> &players) {
    if (players.empty()) {
        return 0;
    }
    int total = 0;
    for (int i = 0; i < (int)players.size(); i++) {
        total += players[i].skill;
    }
    return total / (int)players.size();
}

int skill_median(const vector<Player> &players) {
    if (players.empty()) {
        return 0;
    }
    vector<int> values;
    for (int i = 0; i < (int)players.size(); i++) {
        values.push_back(players[i].skill);
    }
    sort(values.begin(), values.end());
    return values[(int)(values.size() - 1) / 2];
}

string top_sport(const vector<Player> &players, int &count) {
    vector<string> sports;
    vector<int> counts;
    for (int i = 0; i < (int)players.size(); i++) {
        const string &sport = players[i].sport;
        int found = -1;
        for (int j = 0; j < (int)sports.size(); j++) {
            if (sports[j] == sport) {
                found = j;
                break;
            }
        }
        if (found < 0) {
            sports.push_back(sport);
            counts.push_back(1);
        } else {
            counts[found] += 1;
        }
    }
    int best = -1;
    for (int i = 0; i < (int)sports.size(); i++) {
        if (counts[i] > 0 && (best < 0 || counts[i] > counts[best]
                              || (counts[i] == counts[best] && sports[i] < sports[best]))) {
            best = i;
        }
    }
    if (best < 0) {
        count = 0;
        return "-";
    }
    count = counts[best];
    return sports[best];
}

int session_minutes(const Store &store) {
    int minutes = 0;
    for (int i = 0; i < (int)store.sessions.size(); i++) {
        minutes += store.sessions[i].duration();
    }
    return minutes;
}

vector<string> stats_lines(const Store &store) {
    int leader_count = 0;
    string leader = top_sport(store.players, leader_count);
    vector<string> lines;
    lines.push_back("PLAYERS " + to_string(store.players.size()));
    lines.push_back("SESSIONS " + to_string(store.sessions.size()));
    lines.push_back("MINUTES " + to_string(session_minutes(store)));
    lines.push_back("AVG_SKILL " + to_string(skill_mean(store.players)));
    lines.push_back("MEDIAN_SKILL " + to_string(skill_median(store.players)));
    lines.push_back("PAIRS " + to_string(compatible_pair_count(store)));
    lines.push_back("TOP_SPORT " + leader + " " + to_string(leader_count));
    lines.push_back("ACTIVE " + to_string(players_with_games(store)));
    return lines;
}

string find_lines(const vector<Row> &rows) {
    string output = "FIND " + to_string(rows.size());
    for (int i = 0; i < (int)rows.size(); i++) {
        const Row &row = rows[i];
        output += "\n" + to_string(i + 1) + " " + row.pid + " "
            + to_string(row.score) + " " + to_string(row.overlap) + " "
            + to_string(row.gap);
    }
    return output;
}
