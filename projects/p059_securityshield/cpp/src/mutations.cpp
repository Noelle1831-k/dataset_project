#include "app.hpp"

std::vector<std::string> cmdDev(State &state, const std::vector<std::string> &toks) {
    std::vector<std::string> out;
    if (!argCount(toks, 4)) {
        out.push_back("ERR ARGS");
        return out;
    }
    const std::string &did = toks[0];
    const std::string &name = toks[1];
    const std::string &cls = toks[2];
    if (!isIdent(did) || !isIdent(name)) {
        out.push_back("ERR ARGS");
        return out;
    }
    if (!isClass(cls)) {
        out.push_back("ERR CLASS");
        return out;
    }
    int crit = 0;
    if (!parseInteger(toks[3], 1, 5, crit)) {
        out.push_back("ERR ARGS");
        return out;
    }
    if (findDevice(state, did) != NULL) {
        out.push_back("ERR DUP_ID");
        return out;
    }
    if (!addDevice(state, did, name, cls, crit)) {
        out.push_back("ERR LIMIT");
        return out;
    }
    recordUndo(state, "DEV", did, "", 0);
    out.push_back("OK DEV " + did);
    return out;
}

std::vector<std::string> cmdVuln(State &state, const std::vector<std::string> &toks) {
    std::vector<std::string> out;
    if (!argCount(toks, 4)) {
        out.push_back("ERR ARGS");
        return out;
    }
    const std::string &did = toks[0];
    const std::string &vid = toks[1];
    if (!isIdent(did) || !isIdent(vid)) {
        out.push_back("ERR ARGS");
        return out;
    }
    int sev = 0;
    int cvss = 0;
    if (!parseInteger(toks[2], 1, 5, sev) || !parseInteger(toks[3], 0, 10000, cvss)) {
        out.push_back("ERR ARGS");
        return out;
    }
    if (findDevice(state, did) == NULL) {
        out.push_back("ERR NO_DEVICE");
        return out;
    }
    if (findVuln(state, vid) != NULL) {
        out.push_back("ERR DUP_ID");
        return out;
    }
    if (!addVuln(state, did, vid, sev, cvss)) {
        out.push_back("ERR LIMIT");
        return out;
    }
    recordUndo(state, "VULN", did, vid, 0);
    int opens = openCount(state, did);
    out.push_back("OK VULN " + vid + " open=" + std::to_string(opens) + " cost=" +
                  std::to_string(sev * 10));
    return out;
}

std::vector<std::string> cmdPatch(State &state, const std::vector<std::string> &toks) {
    std::vector<std::string> out;
    if (!argCount(toks, 1)) {
        out.push_back("ERR ARGS");
        return out;
    }
    const std::string &vid = toks[0];
    if (!isIdent(vid)) {
        out.push_back("ERR ARGS");
        return out;
    }
    Vuln *vuln = findVuln(state, vid);
    if (vuln == NULL) {
        out.push_back("ERR NO_VULN");
        return out;
    }
    if (vuln->patched) {
        out.push_back("ERR ALREADY");
        return out;
    }
    int cost = vuln->sev * 10;
    if (state.budget < cost) {
        out.push_back("ERR BUDGET");
        return out;
    }
    vuln->patched = true;
    state.budget -= cost;
    recordUndo(state, "PATCH", vuln->dev, vid, cost);
    out.push_back("OK PATCH " + vid + " left=" + std::to_string(state.budget));
    return out;
}

std::vector<std::string> cmdAccess(State &state, const std::vector<std::string> &toks) {
    std::vector<std::string> out;
    if (!argCount(toks, 2)) {
        out.push_back("ERR ARGS");
        return out;
    }
    const std::string &did = toks[0];
    const std::string &verdict = toks[1];
    if (!isIdent(did)) {
        out.push_back("ERR ARGS");
        return out;
    }
    if (!isVerdict(verdict)) {
        out.push_back("ERR VERDICT");
        return out;
    }
    if (findDevice(state, did) == NULL) {
        out.push_back("ERR NO_DEVICE");
        return out;
    }
    if (!addAttempt(state, did, verdict)) {
        out.push_back("ERR LIMIT");
        return out;
    }
    recordUndo(state, "ACCESS", did, "", 0);
    out.push_back("OK ACCESS " + did + " " + verdict);
    return out;
}
