#include "app.hpp"

using namespace std;

vector<string> create_challenge(State &state, const vector<string> &tokens) {
    need_count(tokens, 9);
    string cid = parse_id(tokens[1]);
    string name = tokens[2];
    if (name.empty() || name.size() > 24) {
        throw ParseError("BAD_ARGS");
    }
    int minp = parse_int(tokens[3], 1, 8);
    int maxp = parse_int(tokens[4], 1, 8);
    if (minp > maxp) {
        throw ParseError("RANGE");
    }
    int difficulty = parse_int(tokens[5], 1, 5);
    string mode = tokens[6];
    if (mode != "SCORE" && mode != "MISSIONS") {
        throw ParseError("BAD_MODE");
    }
    int target = parse_int(tokens[7], 1, 1000000);
    int budget = parse_int(tokens[8], 0, 1000000);
    if (find_challenge(state, cid) != nullptr) {
        throw ParseError("DUP_ID");
    }
    Challenge challenge = make_challenge(cid, name, minp, maxp,
        difficulty, mode, target, budget);
    put_challenge(state, challenge);
    Action action;
    action.kind = "CREATE";
    action.old_budget = 0;
    record_action(state, cid, action);
    return vector<string>(1, "OK CREATED " + cid);
}

vector<string> add_mission(State &state, const vector<string> &tokens) {
    need_count(tokens, 6);
    string cid = parse_id(tokens[1]);
    Challenge *challenge = find_challenge(state, cid);
    if (challenge == nullptr) {
        throw ParseError("UNKNOWN_ID");
    }
    string mid = parse_id(tokens[2]);
    int points = parse_int(tokens[3], 0, 100000);
    int cost = parse_int(tokens[4], 0, 100000);
    int required = parse_flag(tokens[5]);
    if (challenge->missions.find(mid) != challenge->missions.end()) {
        throw ParseError("DUP_MISSION");
    }
    if (required == 1 && play_count(*challenge) > 0) {
        throw ParseError("LATE_REQUIRED");
    }
    Mission mission;
    mission.id = mid;
    mission.points = points;
    mission.cost = cost;
    mission.required = required;
    put_mission(*challenge, mission);
    Action action;
    action.kind = "MISSION";
    action.mid = mid;
    action.old_budget = 0;
    record_action(state, cid, action);
    return vector<string>(1, "OK MISSION " + cid + " " + mid);
}

vector<string> set_limit(State &state, const vector<string> &tokens) {
    need_count(tokens, 3);
    string cid = parse_id(tokens[1]);
    Challenge *challenge = find_challenge(state, cid);
    if (challenge == nullptr) {
        throw ParseError("UNKNOWN_ID");
    }
    int budget = parse_int(tokens[2], 0, 1000000);
    int old_budget = challenge->budget;
    challenge->budget = budget;
    Action action;
    action.kind = "LIMIT";
    action.old_budget = old_budget;
    record_action(state, cid, action);
    return vector<string>(1, "OK LIMIT " + cid + " " + to_string(budget));
}

vector<string> add_play(State &state, const vector<string> &tokens) {
    need_count(tokens, 6);
    string cid = parse_id(tokens[1]);
    Challenge *challenge = find_challenge(state, cid);
    if (challenge == nullptr) {
        throw ParseError("UNKNOWN_ID");
    }
    string pid = parse_id(tokens[2]);
    int raw = parse_int(tokens[3], 0, 1000000);
    int extra = parse_int(tokens[4], 0, 1000000);
    vector<string> claims = parse_claim_list(tokens[5], challenge->missions);
    if (challenge->plays.find(pid) != challenge->plays.end()) {
        throw ParseError("DUP_PLAYER");
    }
    int bonus = 0;
    int mission_cost = 0;
    for (size_t i = 0; i < claims.size(); i += 1) {
        Mission mission = challenge->missions[claims[i]];
        bonus += mission.points;
        mission_cost += mission.cost;
    }
    int total = raw + bonus;
    int spend = extra + mission_cost;
    int valid = 1;
    if (spend > challenge->budget || total < challenge->target) {
        valid = 0;
    }
    if (challenge->mode == "MISSIONS") {
        for (size_t i = 0; i < challenge->mission_order.size(); i += 1) {
            string mid = challenge->mission_order[i];
            Mission mission = challenge->missions[mid];
            bool claimed = false;
            for (size_t j = 0; j < claims.size(); j += 1) {
                if (claims[j] == mid) {
                    claimed = true;
                    break;
                }
            }
            if (mission.required == 1 && !claimed) {
                valid = 0;
            }
        }
    }
    Play play;
    play.pid = pid;
    play.raw = raw;
    play.bonus = bonus;
    play.total = total;
    play.extra = extra;
    play.mission_cost = mission_cost;
    play.spend = spend;
    play.valid = valid;
    play.claims = claims;
    put_play(*challenge, play);
    Action action;
    action.kind = "PLAY";
    action.pid = pid;
    action.old_budget = 0;
    record_action(state, cid, action);
    string line = "OK PLAY " + pid + " " + to_string(total) + " " +
        to_string(spend) + " " + to_string(valid);
    return vector<string>(1, line);
}
