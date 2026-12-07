#include "common.hpp"
using namespace std;
using namespace engine;

static i64 scoreFor(const Member& member, const string& skill) {
    int index = skillIndex(skill);
    return member.skills[static_cast<size_t>(index)];
}

vector<Member> engine::ranked(const vector<Member>& members, const string& skill) {
    vector<Member> ordered = members;
    sort(ordered.begin(), ordered.end(), [&skill](const Member& left, const Member& right) {
        i64 leftScore = scoreFor(left, skill);
        i64 rightScore = scoreFor(right, skill);
        if (leftScore != rightScore) return leftScore > rightScore;
        return left.id < right.id;
    });
    return ordered;
}

vector<string> engine::formatFilter(const string& skill, const vector<Member>& members, i64 low, i64 high) {
    vector<Member> selected;
    for (const Member& member : members) {
        i64 score = scoreFor(member, skill);
        if (score >= low && score <= high) selected.push_back(member);
    }
    vector<Member> ordered = ranked(selected, skill);
    vector<string> lines{"FILTER skill=" + skill + " count=" + to_string(ordered.size())};
    for (const Member& member : ordered) {
        lines.push_back("MEMBER id=" + member.id + " score=" + to_string(scoreFor(member, skill)));
    }
    return lines;
}

vector<string> engine::formatLeaderboard(const string& skill, const vector<Member>& members, i64 limit) {
    vector<Member> ordered = ranked(members, skill);
    i64 requested = min<i64>(limit, static_cast<i64>(ordered.size()));
    vector<string> lines{"LEADERBOARD skill=" + skill + " entries=" + to_string(requested)};
    for (i64 index = 0; index < requested; ++index) {
        const Member& member = ordered[static_cast<size_t>(index)];
        lines.push_back("RANK pos=" + to_string(index + 1) + " id=" + member.id +
                        " score=" + to_string(scoreFor(member, skill)));
    }
    return lines;
}
