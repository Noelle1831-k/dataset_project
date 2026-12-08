#include "common.hpp"

#include <functional>

namespace engine {

using namespace std;

namespace {

bool distinct_contains(const vector<string> &seen, const string &value) {
    return find(seen.begin(), seen.end(), value) != seen.end();
}

}  // namespace

vector<Member> srch_filter(const vector<Member> &members, const string *klass,
                           const string *role, const int *min_atk, const int *max_atk) {
    vector<Member> selected;
    for (const Member &member : members) {
        if (klass != nullptr && member.klass != *klass) {
            continue;
        }
        if (role != nullptr && member.role != *role) {
            continue;
        }
        if (min_atk != nullptr && member.atk < *min_atk) {
            continue;
        }
        if (max_atk != nullptr && member.atk > *max_atk) {
            continue;
        }
        selected.push_back(member);
    }
    return selected;
}

i64 srch_party_score(const vector<Member> &members) {
    size_t count = members.size();
    if (count == 0) {
        return 0;
    }
    i64 off = 0;
    i64 guard = 0;
    i64 sup = 0;
    vector<string> classes;
    vector<string> roles;
    for (const Member &member : members) {
        off += member.atk;
        guard += member.def;
        sup += member.sup;
        if (!distinct_contains(classes, member.klass)) {
            classes.push_back(member.klass);
        }
        if (!distinct_contains(roles, member.role)) {
            roles.push_back(member.role);
        }
    }
    i64 total = off + guard + sup;
    i64 highest = max(off, max(guard, sup));
    i64 lowest = min(off, min(guard, sup));
    i64 balance = highest > 0 ? (lowest * 1000) / highest : 0;
    i64 synergy = static_cast<i64>(classes.size()) * 12;
    i64 coverage = roles.size() == 3 ? 40 : 0;
    return (total / static_cast<i64>(count)) + (balance / 10) + synergy + coverage;
}

Status srch_best_party(const vector<Member> &members, int size, vector<string> &ids,
                       i64 &score) {
    ids.clear();
    score = 0;
    if (size < 1 || size > 4 || members.size() < static_cast<size_t>(size)) {
        return Status::PartySize;
    }
    // Enumerate ascending id combinations and keep the first maximal score,
    // so ties resolve to the lexicographically smallest id tuple.
    vector<i64> best_score(1, -1);
    vector<string> best_ids;
    vector<Member> chosen;
    const size_t target = static_cast<size_t>(size);
    function<void(size_t)> visit = [&](size_t start) {
        if (chosen.size() == target) {
            i64 value = srch_party_score(chosen);
            if (value > best_score[0]) {
                best_score[0] = value;
                best_ids.clear();
                for (const Member &member : chosen) {
                    best_ids.push_back(member.ident);
                }
            }
            return;
        }
        size_t need = target - chosen.size();
        size_t limit = members.size() - need + 1;
        for (size_t index = start; index < limit; ++index) {
            chosen.push_back(members[index]);
            visit(index + 1);
            chosen.pop_back();
        }
    };
    visit(0);
    ids = best_ids;
    score = best_score[0];
    return Status::Ok;
}

}  // namespace engine
