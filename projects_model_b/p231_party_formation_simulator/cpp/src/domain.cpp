#include "common.hpp"

using namespace std;
using namespace engine;

namespace {

const array<const char *, 4> kRoles = {"TANK", "DPS", "HEALER", "SUPPORT"};

bool known_role(const string &role) {
    for (const char *candidate : kRoles) {
        if (role == candidate) {
            return true;
        }
    }
    return false;
}

}  // namespace

i64 engine::dom_clamp_score(i64 value) {
    if (value < 0) {
        return 0;
    }
    if (value > 10000) {
        return 10000;
    }
    return value;
}

Status engine::dom_make_hero(const string &hero_id, const string &role,
                             i64 power, i64 synergy, i64 step, Hero &hero,
                             string &error) {
    string canonical = role;
    for (char &character : canonical) {
        character = static_cast<char>(toupper(character));
    }
    if (!known_role(canonical)) {
        return fail(Status::BadRole, error, "ERR BAD_ROLE");
    }
    if (power < 0 || power > 10000 || synergy < 0 || synergy > 10000) {
        return fail(Status::Bounds, error, "ERR BOUNDS");
    }
    hero.id = hero_id;
    hero.role = canonical;
    hero.power = power;
    hero.synergy = synergy;
    hero.registered_step = step;
    return Status::Ok;
}

Status engine::dom_make_party(const string &party_id,
                              const vector<string> &members, i64 step,
                              Party &party, string &error) {
    if (members.size() < 3 || members.size() > 5) {
        return fail(Status::PartySize, error, "ERR PARTY_SIZE");
    }
    set<string> unique(members.begin(), members.end());
    if (unique.size() != members.size()) {
        return fail(Status::MemberDup, error, "ERR MEMBER_DUP");
    }
    party.id = party_id;
    party.members = members;
    party.formed_step = step;
    return Status::Ok;
}
