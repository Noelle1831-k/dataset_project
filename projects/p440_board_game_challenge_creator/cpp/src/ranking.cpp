#include "app.hpp"

using namespace std;

bool compare_plays(const Play &left, const Play &right) {
    if (left.total != right.total) {
        return left.total > right.total;
    }
    if (left.spend != right.spend) {
        return left.spend < right.spend;
    }
    return left.pid < right.pid;
}

vector<Play> ordered_plays(const Challenge &challenge) {
    vector<Play> plays;
    for (size_t i = 0; i < challenge.play_order.size(); i += 1) {
        plays.push_back(challenge.plays.at(challenge.play_order[i]));
    }
    for (size_t i = 0; i < plays.size(); i += 1) {
        for (size_t j = i + 1; j < plays.size(); j += 1) {
            if (compare_plays(plays[j], plays[i])) {
                Play temp = plays[i];
                plays[i] = plays[j];
                plays[j] = temp;
            }
        }
    }
    return plays;
}

vector<string> rank_lines(const Challenge &challenge, int limit) {
    vector<Play> ordered = ordered_plays(challenge);
    int shown = limit;
    if (shown > static_cast<int>(ordered.size())) {
        shown = static_cast<int>(ordered.size());
    }
    vector<string> lines;
    lines.push_back("RANK " + challenge.id + " " + to_string(shown));
    for (int i = 0; i < shown; i += 1) {
        Play play = ordered[i];
        lines.push_back("ENTRY " + to_string(i + 1) + " " + play.pid + " " +
            to_string(play.total) + " " + to_string(play.spend) + " " +
            to_string(play.valid));
    }
    return lines;
}
