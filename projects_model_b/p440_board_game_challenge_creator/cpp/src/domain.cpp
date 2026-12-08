#include "common.hpp"

using namespace std;

namespace engine {

const vector<string> kBoards = {"ISLAND", "DUNGEON", "TRADE", "SIEGE", "RACE"};
const vector<string> kKinds = {"SURVIVE", "COLLECT", "CONQUER", "ESCORT", "DEFEND"};
const vector<string> kTiers = {"BROKEN", "FRAGILE", "BALANCED", "STRONG", "ELITE"};

string status_text(Status status) {
    switch (status) {
        case Status::Ok:
            return "";
        case Status::BadArg:
            return "ARG";
        case Status::NotFound:
            return "NOT_FOUND";
        case Status::Empty:
            return "EMPTY";
        case Status::Duplicate:
            return "DUPLICATE";
        case Status::Limit:
            return "LIMIT";
        case Status::Range:
            return "RANGE";
        case Status::Syntax:
            return "SYNTAX";
        case Status::UnknownCmd:
            return "UNKNOWN_CMD";
    }
    return "ARG";
}

i64 mission_targets(const Challenge &challenge) {
    i64 total = 0;
    for (const Mission &mission : challenge.missions) {
        total += mission.target;
    }
    return total;
}

i64 mission_count(const Challenge &challenge) {
    return static_cast<i64>(challenge.missions.size());
}

Status set_config(Challenge &challenge, const string &key, i64 number, const string &text) {
    if (key == "board") {
        challenge.board = text;
        return Status::Ok;
    }
    if (key == "players") {
        challenge.players = number;
        return Status::Ok;
    }
    if (key == "difficulty") {
        challenge.difficulty = number;
        return Status::Ok;
    }
    if (key == "resources") {
        challenge.resources = number;
        return Status::Ok;
    }
    return Status::BadArg;
}

Status attach_mission(Challenge &challenge, const string &name, const string &kind, i64 target) {
    if (challenge.missions.size() >= 8) {
        return Status::Limit;
    }
    for (const Mission &mission : challenge.missions) {
        if (mission.name == name) {
            return Status::Duplicate;
        }
    }
    challenge.missions.push_back(Mission{name, kind, target});
    return Status::Ok;
}

bool valid_state(const Challenge &challenge) {
    if (find(kBoards.begin(), kBoards.end(), challenge.board) == kBoards.end()) {
        return false;
    }
    if (challenge.players < 2 || challenge.players > 6) {
        return false;
    }
    if (challenge.difficulty < 1 || challenge.difficulty > 5) {
        return false;
    }
    if (challenge.resources < 0 || challenge.resources > 9999) {
        return false;
    }
    return challenge.missions.size() <= 8;
}

}  // namespace engine
