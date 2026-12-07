#include "app.hpp"

using namespace std;

EvalInfo evalQuest(const State &state, const Quest &quest) {
    EvalInfo info;
    info.need = quest.diff * 100;
    info.power = teamPower(state, quest);
    info.roles = roleCoverage(state, quest);
    long ratio = 0;
    if (info.need > 0) {
        ratio = (long)info.power * 6000 / info.need;
    }
    if (ratio > 6000) {
        ratio = 6000;
    }
    long score = ratio + info.roles * 1000;
    if (score > 10000) {
        score = 10000;
    }
    info.score = (int)score;
    info.hint = "WEAK";
    if (info.score >= 8000) {
        info.hint = "READY";
    } else if (info.score >= 5000) {
        info.hint = "RISKY";
    }
    return info;
}

vector<string> cmdEval(State &state, History &hist,
                       const vector<string> &tokens) {
    (void)hist;
    if (tokens.size() != 2) {
        return vector<string>{"ERR SYNTAX"};
    }
    long qidValue = 0;
    if (!parseInteger(tokens[1], qidValue)) {
        return vector<string>{"ERR ARG"};
    }
    int qid = (int)qidValue;
    map<int, Quest>::const_iterator it = state.quests.find(qid);
    if (it == state.quests.end()) {
        return vector<string>{"ERR NOTFOUND"};
    }
    EvalInfo info = evalQuest(state, it->second);
    return vector<string>{"EVAL " + to_string(qid) + " SCORE " +
                          to_string(info.score) + " POWER " +
                          to_string(info.power) + " ROLES " +
                          to_string(info.roles) + " NEED " + to_string(info.need) +
                          " STATUS " + info.hint};
}

struct RankRow {
    int qid;
    int score;
    int deadline;
    string hint;
};

static bool rankBefore(const RankRow &a, const RankRow &b) {
    if (a.score != b.score) {
        return a.score > b.score;
    }
    if (a.deadline != b.deadline) {
        return a.deadline < b.deadline;
    }
    return a.qid < b.qid;
}

static vector<string> rankOpen(State &state, int limit) {
    vector<RankRow> rows;
    for (auto &entry : state.quests) {
        Quest &quest = entry.second;
        if (quest.status != OPEN_STATUS) {
            continue;
        }
        EvalInfo info = evalQuest(state, quest);
        RankRow row;
        row.qid = quest.id;
        row.score = info.score;
        row.deadline = quest.deadline;
        row.hint = info.hint;
        rows.push_back(row);
    }
    sort(rows.begin(), rows.end(), rankBefore);
    vector<string> lines;
    int shown = 0;
    for (size_t i = 0; i < rows.size(); i += 1) {
        if (shown >= limit) {
            break;
        }
        shown += 1;
        lines.push_back("RANK " + to_string(shown) + " " + to_string(rows[i].qid) +
                        " " + to_string(rows[i].score) + " " + rows[i].hint);
    }
    lines.push_back("OK " + to_string(shown));
    return lines;
}

vector<string> cmdRank(State &state, History &hist,
                       const vector<string> &tokens) {
    (void)hist;
    if (tokens.size() != 2) {
        return vector<string>{"ERR SYNTAX"};
    }
    long limitValue = 0;
    if (!parseInteger(tokens[1], limitValue)) {
        return vector<string>{"ERR ARG"};
    }
    if (!inRange(limitValue, 1, MAX_QUESTS)) {
        return vector<string>{"ERR RANGE"};
    }
    return rankOpen(state, (int)limitValue);
}
