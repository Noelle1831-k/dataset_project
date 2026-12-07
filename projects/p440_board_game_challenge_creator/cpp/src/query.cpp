#include "app.hpp"

using namespace std;

string info_line(const Challenge &challenge) {
    return "CHALLENGE " + challenge.id + " " + challenge.name + " " +
        to_string(challenge.minp) + " " + to_string(challenge.maxp) + " " +
        to_string(challenge.difficulty) + " " + challenge.mode + " " +
        to_string(challenge.target) + " " + to_string(challenge.budget) + " " +
        to_string(challenge.mission_order.size()) + " " +
        to_string(challenge.play_order.size());
}

vector<string> mission_lines(const Challenge &challenge, bool required_only) {
    vector<string> lines;
    for (size_t i = 0; i < challenge.mission_order.size(); i += 1) {
        string mid = challenge.mission_order[i];
        Mission mission = challenge.missions.at(mid);
        if (required_only && mission.required == 0) {
            continue;
        }
        lines.push_back("MISSION " + mid + " " + to_string(mission.points) +
            " " + to_string(mission.cost) + " " + to_string(mission.required));
    }
    return lines;
}

string play_line(const Play &play) {
    return "PLAY " + play.pid + " " + to_string(play.raw) + " " +
        to_string(play.bonus) + " " + to_string(play.total) + " " +
        to_string(play.extra) + " " + to_string(play.mission_cost) + " " +
        to_string(play.spend) + " " + to_string(play.valid);
}

vector<string> select_plays(const Challenge &challenge, const string &view) {
    vector<string> selected;
    if (view == "PLAYS" || view == "INFO") {
        selected = challenge.play_order;
        return selected;
    }
    if (view == "VALID" || view == "INVALID") {
        int wanted = 1;
        if (view == "INVALID") {
            wanted = 0;
        }
        for (size_t i = 0; i < challenge.play_order.size(); i += 1) {
            string pid = challenge.play_order[i];
            Play play = challenge.plays.at(pid);
            if (play.valid == wanted) {
                selected.push_back(pid);
            }
        }
        return selected;
    }
    throw ParseError("BAD_ARGS");
}

vector<string> answer(const Challenge &challenge, const string &view) {
    if (view == "INFO") {
        return vector<string>(1, info_line(challenge));
    }
    if (view == "MISSIONS") {
        return mission_lines(challenge, false);
    }
    if (view == "PLAYS" || view == "VALID" || view == "INVALID") {
        vector<string> selected = select_plays(challenge, view);
        vector<string> lines;
        for (size_t i = 0; i < selected.size(); i += 1) {
            lines.push_back(play_line(challenge.plays.at(selected[i])));
        }
        return lines;
    }
    throw ParseError("BAD_ARGS");
}
