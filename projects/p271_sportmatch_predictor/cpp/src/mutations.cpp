#include "app.hpp"

using namespace std;

vector<string> cmd_team(const vector<string> &tokens, Store &store, History &hist) {
    vector<string> out;
    if (!arg_count(tokens, 7)) {
        out.push_back("ERR ARG_COUNT");
        return out;
    }
    const string &tid = tokens[1];
    const string &sport = tokens[2];
    if (!is_id(tid) || !is_id(sport)) {
        out.push_back("ERR BAD_ID");
        return out;
    }
    vector<long long> nums;
    for (size_t i = 3; i < 8; i += 1) {
        long long value = 0;
        if (!parse_nonneg(tokens[i], value)) {
            out.push_back("ERR BAD_INT");
            return out;
        }
        nums.push_back(value);
    }
    Team fresh = make_team(sport, nums[0], nums[1], nums[2], nums[3], nums[4]);
    if (team_exists(store, tid)) {
        Team previous = snapshot_team(store, tid);
        store.teams[tid] = fresh;
        record_action(hist, "TEAM_UPDATE", tid, &previous);
        out.push_back("OK TEAM " + tid + " UPDATE");
        return out;
    }
    store.teams[tid] = fresh;
    record_action(hist, "TEAM_NEW", tid, NULL);
    out.push_back("OK TEAM " + tid + " NEW");
    return out;
}

vector<string> cmd_fixture(const vector<string> &tokens, Store &store, History &hist) {
    vector<string> out;
    if (!arg_count(tokens, 3)) {
        out.push_back("ERR ARG_COUNT");
        return out;
    }
    const string &fid = tokens[1];
    const string &home = tokens[2];
    const string &away = tokens[3];
    if (!is_id(fid) || !is_id(home) || !is_id(away)) {
        out.push_back("ERR BAD_ID");
        return out;
    }
    if (fixture_exists(store, fid)) {
        out.push_back("ERR DUP_FIXTURE");
        return out;
    }
    if (!team_exists(store, home) || !team_exists(store, away)) {
        out.push_back("ERR NO_TEAM");
        return out;
    }
    if (home == away) {
        out.push_back("ERR SAME_TEAM");
        return out;
    }
    if (store.teams.at(home).sport != store.teams.at(away).sport) {
        out.push_back("ERR SPORT_MISMATCH");
        return out;
    }
    store.seq += 1;
    Fixture fixture = make_fixture(home, away, store.teams.at(home).sport, store.seq);
    store.fixtures[fid] = fixture;
    record_action(hist, "FIXTURE", fid, NULL);
    out.push_back("OK FIXTURE " + fid);
    return out;
}

vector<string> cmd_predict(const vector<string> &tokens, Store &store, History &hist) {
    vector<string> out;
    if (!arg_count(tokens, 1)) {
        out.push_back("ERR ARG_COUNT");
        return out;
    }
    const string &fid = tokens[1];
    if (!is_id(fid)) {
        out.push_back("ERR BAD_ID");
        return out;
    }
    if (!fixture_exists(store, fid)) {
        out.push_back("ERR NO_FIXTURE");
        return out;
    }
    Fixture &fixture = store.fixtures.at(fid);
    if (fixture.has_pred) {
        out.push_back("ERR DUP_PREDICT");
        return out;
    }
    long long p_home = 0;
    long long p_draw = 0;
    long long p_away = 0;
    distribution(store, fid, p_home, p_draw, p_away);
    string pick = pick_outcome(p_home, p_draw, p_away);
    fixture.has_pred = true;
    fixture.ph = p_home;
    fixture.pd = p_draw;
    fixture.pa = p_away;
    fixture.pick = pick;
    record_action(hist, "PREDICT", fid, NULL);
    long long conf = max3(p_home, p_draw, p_away);
    string line = "PREDICT " + fid + " " + to_string(p_home) + " " + to_string(p_draw);
    line += " " + to_string(p_away) + " " + pick + " " + to_string(conf);
    out.push_back(line);
    return out;
}

vector<string> cmd_eval(const vector<string> &tokens, Store &store, History &hist) {
    vector<string> out;
    if (!arg_count(tokens, 3)) {
        out.push_back("ERR ARG_COUNT");
        return out;
    }
    const string &fid = tokens[1];
    if (!is_id(fid)) {
        out.push_back("ERR BAD_ID");
        return out;
    }
    long long home_score = 0;
    long long away_score = 0;
    if (!parse_nonneg(tokens[2], home_score) || !parse_nonneg(tokens[3], away_score)) {
        out.push_back("ERR BAD_INT");
        return out;
    }
    if (!fixture_exists(store, fid)) {
        out.push_back("ERR NO_FIXTURE");
        return out;
    }
    Fixture &fixture = store.fixtures.at(fid);
    if (!fixture.has_pred) {
        out.push_back("ERR NO_PREDICT");
        return out;
    }
    if (fixture.evaluated) {
        out.push_back("ERR DUP_EVAL");
        return out;
    }
    string actual = "AWAY";
    if (home_score > away_score) {
        actual = "HOME";
    } else if (home_score == away_score) {
        actual = "DRAW";
    }
    long long skill = skill_score(fixture.ph, fixture.pd, fixture.pa, actual);
    fixture.evaluated = true;
    fixture.actual = actual;
    fixture.skill = skill;
    record_action(hist, "EVAL", fid, NULL);
    long long correct = fixture.pick == actual ? 1 : 0;
    string line = "EVAL " + fid + " " + actual + " " + to_string(correct) + " " + to_string(skill);
    out.push_back(line);
    return out;
}
