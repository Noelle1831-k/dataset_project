#include "app.hpp"

using namespace std;

string doInit(Store &st, const vector<string> &fields) {
    if (fields.size() != 4) {
        return errCode("SYNTAX");
    }
    string name = fields[1];
    if (!validToken(name)) {
        return errCode("TOKEN");
    }
    long long target = 0;
    if (!parseStrictInt(fields[2], target)) {
        return errCode("ARG");
    }
    if (!inRange(target, 0, MAX_TARGET)) {
        return errCode("RANGE");
    }
    long long turns = 0;
    if (!parseStrictInt(fields[3], turns)) {
        return errCode("ARG");
    }
    if (!inRange(turns, 1, MAX_TURNS)) {
        return errCode("RANGE");
    }
    if (st.active) {
        return errCode("INIT");
    }
    storeInit(st, name, target, turns);
    return "OK INIT " + name + " " + to_string(target) + " "
           + to_string(turns);
}

string doAdd(Store &st, History &hist, const vector<string> &fields) {
    if (fields.size() != 5) {
        return errCode("SYNTAX");
    }
    string pid = fields[1];
    string name = fields[2];
    if (!validToken(pid) || !validToken(name)) {
        return errCode("TOKEN");
    }
    long long points = 0;
    if (!parseStrictInt(fields[3], points)) {
        return errCode("ARG");
    }
    if (!inRange(points, -MAX_POINTS, MAX_POINTS)) {
        return errCode("RANGE");
    }
    long long risk = 0;
    if (!parseStrictInt(fields[4], risk)) {
        return errCode("ARG");
    }
    if (!inRange(risk, 0, MAX_RISK)) {
        return errCode("RANGE");
    }
    if (storeHas(st, pid)) {
        return errCode("DUP");
    }
    if (storeAtCapacity(st)) {
        return errCode("CAP");
    }
    long long turn = storeNextTurn(st);
    Play play = makePlay(pid, name, points, risk, turn);
    storeInsert(st, play);
    histRecord(hist, "ADD", play);
    return "OK ADD " + pid + " " + to_string(turn);
}

string doUpd(Store &st, History &hist, const vector<string> &fields) {
    if (fields.size() != 4) {
        return errCode("SYNTAX");
    }
    string pid = fields[1];
    if (!validToken(pid)) {
        return errCode("TOKEN");
    }
    long long points = 0;
    if (!parseStrictInt(fields[2], points)) {
        return errCode("ARG");
    }
    if (!inRange(points, -MAX_POINTS, MAX_POINTS)) {
        return errCode("RANGE");
    }
    long long risk = 0;
    if (!parseStrictInt(fields[3], risk)) {
        return errCode("ARG");
    }
    if (!inRange(risk, 0, MAX_RISK)) {
        return errCode("RANGE");
    }
    long long idx = storeIndexOf(st, pid);
    if (idx < 0) {
        return errCode("NOT_FOUND");
    }
    histRecord(hist, "UPD", st.plays[idx]);
    st.plays[idx].points = points;
    st.plays[idx].risk = risk;
    return "OK UPD " + pid;
}

string doDel(Store &st, History &hist, const vector<string> &fields) {
    if (fields.size() != 2) {
        return errCode("SYNTAX");
    }
    string pid = fields[1];
    if (!validToken(pid)) {
        return errCode("TOKEN");
    }
    long long idx = storeIndexOf(st, pid);
    if (idx < 0) {
        return errCode("NOT_FOUND");
    }
    histRecord(hist, "DEL", st.plays[idx]);
    storeRemoveAt(st, idx);
    return "OK DEL " + pid;
}
