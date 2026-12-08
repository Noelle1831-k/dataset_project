#include "../src/common.hpp"
using namespace std;
using namespace engine;

namespace engine {

vector<const Character *> srch_resolve_members(const Registry &reg, const Party &party) {
    vector<const Character *> members;
    for (size_t i = 0; i < party.members.size(); ++i) {
        const Character *ch = reg_find_char(reg, party.members[i]);
        if (ch != nullptr) {
            members.push_back(ch);
        }
    }
    return members;
}

vector<Entry> srch_party_entries(const Registry &reg) {
    vector<Entry> entries;
    vector<Party> parties = reg_active_parties(reg);
    for (size_t i = 0; i < parties.size(); ++i) {
        vector<const Character *> members = srch_resolve_members(reg, parties[i]);
        if (members.empty()) {
            continue;
        }
        entries.push_back(ops_score(parties[i], members));
    }
    return entries;
}

namespace {
bool entry_less(const Entry &left, const Entry &right) {
    if (left.score != right.score) {
        return left.score > right.score;
    }
    if (left.harmony != right.harmony) {
        return left.harmony > right.harmony;
    }
    if (left.roles != right.roles) {
        return left.roles > right.roles;
    }
    return left.pid < right.pid;
}
}  // namespace

void srch_sort_entries(vector<Entry> &entries) {
    sort(entries.begin(), entries.end(), entry_less);
}

vector<Entry> srch_leaderboard(const Registry &reg, i64 limit) {
    vector<Entry> entries = srch_party_entries(reg);
    srch_sort_entries(entries);
    size_t want = static_cast<size_t>(limit);
    if (entries.size() > want) {
        entries.resize(want);
    }
    return entries;
}

bool srch_top_entry(const Registry &reg, Entry &out) {
    vector<Entry> entries = srch_party_entries(reg);
    if (entries.empty()) {
        return false;
    }
    srch_sort_entries(entries);
    out = entries[0];
    return true;
}
}  // namespace engine
