#include "../src/common.hpp"
using namespace std;
using namespace engine;

namespace engine {

int reg_count_chars(const Registry &reg) {
    int total = 0;
    for (size_t i = 0; i < reg.chars.size(); ++i) {
        if (reg.chars[i].active) {
            ++total;
        }
    }
    return total;
}

int reg_count_parties(const Registry &reg) {
    int total = 0;
    for (size_t i = 0; i < reg.parties.size(); ++i) {
        if (reg.parties[i].active) {
            ++total;
        }
    }
    return total;
}

Character *reg_find_char(Registry &reg, const string &cid) {
    for (size_t i = 0; i < reg.chars.size(); ++i) {
        if (reg.chars[i].active && reg.chars[i].cid == cid) {
            return &reg.chars[i];
        }
    }
    return nullptr;
}

const Character *reg_find_char(const Registry &reg, const string &cid) {
    for (size_t i = 0; i < reg.chars.size(); ++i) {
        if (reg.chars[i].active && reg.chars[i].cid == cid) {
            return &reg.chars[i];
        }
    }
    return nullptr;
}

Party *reg_find_party(Registry &reg, const string &pid) {
    for (size_t i = 0; i < reg.parties.size(); ++i) {
        if (reg.parties[i].active && reg.parties[i].pid == pid) {
            return &reg.parties[i];
        }
    }
    return nullptr;
}

int reg_slot_for(const Registry &reg, const string &cid) {
    for (size_t i = 0; i < reg.chars.size(); ++i) {
        if (reg.chars[i].cid == cid) {
            return static_cast<int>(i);
        }
    }
    return -1;
}

bool reg_add_char(Registry &reg, const Character &ch) {
    int slot = reg_slot_for(reg, ch.cid);
    if (slot >= 0) {
        reg.chars[static_cast<size_t>(slot)] = ch;
        return true;
    }
    if (reg.chars.size() >= static_cast<size_t>(kMaxChars)) {
        return false;
    }
    reg.chars.push_back(ch);
    return true;
}

int reg_drop_char(Registry &reg, const string &cid) {
    int slot = -1;
    for (size_t i = 0; i < reg.chars.size(); ++i) {
        if (reg.chars[i].active && reg.chars[i].cid == cid) {
            slot = static_cast<int>(i);
            break;
        }
    }
    if (slot < 0) {
        return -1;
    }
    reg.chars[static_cast<size_t>(slot)].active = false;
    int touched = 0;
    for (size_t i = 0; i < reg.parties.size(); ++i) {
        Party &party = reg.parties[i];
        if (!party.active) {
            continue;
        }
        bool present = false;
        for (size_t m = 0; m < party.members.size(); ++m) {
            if (party.members[m] == cid) {
                present = true;
                break;
            }
        }
        if (!present) {
            continue;
        }
        party.members.erase(remove(party.members.begin(), party.members.end(), cid), party.members.end());
        ++touched;
        if (party.members.empty()) {
            party.active = false;
        }
    }
    return touched;
}

bool reg_add_party(Registry &reg, const Party &party) {
    if (party.members.size() > static_cast<size_t>(kMaxMembers)) {
        return false;
    }
    int slot = -1;
    for (size_t i = 0; i < reg.parties.size(); ++i) {
        if (reg.parties[i].pid == party.pid) {
            slot = static_cast<int>(i);
            break;
        }
    }
    if (slot >= 0) {
        reg.parties[static_cast<size_t>(slot)] = party;
        return true;
    }
    if (reg.parties.size() >= static_cast<size_t>(kMaxParties)) {
        return false;
    }
    reg.parties.push_back(party);
    return true;
}

vector<Party> reg_active_parties(const Registry &reg) {
    vector<Party> active;
    for (size_t i = 0; i < reg.parties.size(); ++i) {
        if (reg.parties[i].active) {
            active.push_back(reg.parties[i]);
        }
    }
    return active;
}

Snapshot reg_snapshot(const Registry &reg) {
    Snapshot snap;
    snap.chars = reg.chars;
    snap.parties = reg.parties;
    return snap;
}

void reg_restore(Registry &reg, const Snapshot &snap) {
    reg.chars = snap.chars;
    reg.parties = snap.parties;
}
}  // namespace engine
