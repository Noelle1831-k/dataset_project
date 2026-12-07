#include "common.hpp"

using namespace std;
using namespace engine;

vector<Member> engine::filter_members(const vector<Member>& members, int role,
                                       int minimum, int maximum) {
    vector<Member> selected;
    for (const Member& member : members) {
        if (role >= 0 && member.role != role) {
            continue;
        }
        if (member.age < minimum) {
            continue;
        }
        if (member.age > maximum) {
            continue;
        }
        selected.push_back(member);
    }
    return selected;
}

vector<Member> engine::leaderboard(const vector<Member>& members,
                                   const string& metric, int top) {
    vector<Member> ranked = members;
    sort(ranked.begin(), ranked.end(), [&metric](const Member& left, const Member& right) {
        const i64 left_value = metric_value(left, metric);
        const i64 right_value = metric_value(right, metric);
        const bool descending = metric == "score" || metric == "steps" || metric == "logs";
        if (left_value != right_value) {
            return descending ? left_value > right_value : left_value < right_value;
        }
        return left.id < right.id;
    });
    if (static_cast<int>(ranked.size()) > top) {
        ranked.resize(static_cast<size_t>(top));
    }
    return ranked;
}

int engine::next_appointment(const Repository& repository, const string& member_id) {
    const vector<Appointment> rows = repository.appointments_for(member_id);
    return rows.empty() ? -1 : rows.front().day;
}
