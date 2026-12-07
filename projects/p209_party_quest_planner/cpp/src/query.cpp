#include "app.hpp"

using namespace std;

static vector<string> listQuests(State &state, const vector<string> &tokens) {
    string tag;
    bool filtered = false;
    if (tokens.size() == 3) {
        if (!validTag(tokens[2])) {
            return vector<string>{"ERR ARG"};
        }
        tag = tokens[2];
        filtered = true;
    }
    vector<string> lines;
    int count = 0;
    for (auto &entry : state.quests) {
        Quest &quest = entry.second;
        if (filtered && quest.tag != tag) {
            continue;
        }
        lines.push_back("Q " + to_string(quest.id) + " " + quest.name + " " +
                        quest.status + " " + quest.tag + " " +
                        to_string(quest.diff) + " " + to_string(quest.deadline) +
                        " " + to_string((int)quest.team.size()) + " " +
                        to_string(quest.work));
        count += 1;
    }
    if (count == 0) {
        lines.push_back("OK EMPTY");
    } else {
        lines.push_back("OK " + to_string(count));
    }
    return lines;
}

static vector<string> listMembers(State &state, const vector<string> &tokens) {
    string role;
    bool filtered = false;
    if (tokens.size() == 3) {
        int index = roleIndex(tokens[2]);
        if (index < 0) {
            return vector<string>{"ERR ARG"};
        }
        role = ROLES[index];
        filtered = true;
    }
    vector<string> lines;
    int count = 0;
    for (auto &entry : state.members) {
        Member &member = entry.second;
        if (filtered && member.role != role) {
            continue;
        }
        lines.push_back("M " + to_string(member.id) + " " + member.name + " " +
                        member.role + " " + to_string(member.power) + " " +
                        to_string(member.quest));
        count += 1;
    }
    if (count == 0) {
        lines.push_back("OK EMPTY");
    } else {
        lines.push_back("OK " + to_string(count));
    }
    return lines;
}

vector<string> cmdList(State &state, History &hist,
                       const vector<string> &tokens) {
    (void)hist;
    if (tokens.size() < 2 || tokens.size() > 3) {
        return vector<string>{"ERR SYNTAX"};
    }
    string kind = tokens[1];
    for (size_t i = 0; i < kind.size(); i += 1) {
        kind[i] = (char)toupper((unsigned char)kind[i]);
    }
    if (kind == "QUESTS") {
        return listQuests(state, tokens);
    }
    if (kind == "MEMBERS") {
        return listMembers(state, tokens);
    }
    return vector<string>{"ERR SYNTAX"};
}
