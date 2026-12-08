#include "common.hpp"

#include <cctype>

using namespace std;
using namespace engine;

i64 Combatant::score() const {
    return bounty / 10 + kills * 100 + hp * 2 + ammo * 3 + acc / 100;
}

string engine::dom_lower(string value) {
    for (char& ch : value) {
        ch = static_cast<char>(tolower(static_cast<unsigned char>(ch)));
    }
    return value;
}

bool engine::dom_is_role(const string& role) {
    return role == "cowboy" || role == "outlaw" || role == "deputy"
        || role == "townsfolk";
}

bool engine::dom_is_weapon(const string& weapon) {
    return weapon == "revolver" || weapon == "shotgun" || weapon == "rifle";
}

string engine::dom_read_text(const map<string, string>& args,
                             const string& key) {
    auto found = args.find(key);
    if (found == args.end() || found->second.empty()) {
        throw DomainError("ARG");
    }
    return found->second;
}

i64 engine::dom_read_int(const map<string, string>& args,
                         const string& key, i64 low, i64 high,
                         bool optional, i64 fallback) {
    auto found = args.find(key);
    if (found == args.end()) {
        if (!optional) {
            throw DomainError("ARG");
        }
        return fallback;
    }
    string body = (!found->second.empty() && found->second.front() == '-')
        ? found->second.substr(1) : found->second;
    if (body.empty()) {
        throw DomainError("ARG");
    }
    for (char ch : body) {
        if (ch < '0' || ch > '9') {
            throw DomainError("ARG");
        }
    }
    i64 value = 0;
    try {
        value = stoll(found->second);
    } catch (const exception&) {
        throw DomainError("RANGE");
    }
    if (value < low || value > high) {
        throw DomainError("RANGE");
    }
    return value;
}

Combatant engine::dom_build(const map<string, string>& args) {
    string ident = dom_read_text(args, "id");
    bool identOk = !ident.empty() && ident.size() <= 16
        && isalpha(static_cast<unsigned char>(ident.front())) != 0;
    for (char ch : ident) {
        identOk = identOk && (isalnum(static_cast<unsigned char>(ch)) != 0
                              || ch == '_' || ch == '-');
    }
    if (!identOk) {
        throw DomainError("ARG");
    }
    string name = dom_read_text(args, "name");
    bool nameOk = !name.empty() && name.size() <= 24;
    for (char ch : name) {
        nameOk = nameOk && (isalnum(static_cast<unsigned char>(ch)) != 0
                            || ch == '_' || ch == '-');
    }
    if (!nameOk) {
        throw DomainError("ARG");
    }
    string role = dom_norm_role(dom_read_text(args, "role"));
    auto weaponIt = args.find("weapon");
    string weapon = weaponIt == args.end() ? "revolver" : dom_norm_weapon(weaponIt->second);
    Combatant entity;
    entity.ident = dom_lower(ident);
    entity.name = name;
    entity.role = role;
    entity.weapon = weapon;
    entity.hp = dom_read_int(args, "hp", 1, HP_MAX);
    entity.ammo = dom_read_int(args, "ammo", 0, AMMO_MAX);
    entity.acc = dom_read_int(args, "acc", 0, ACC_MAX);
    entity.bounty = dom_read_int(args, "bounty", 0, BOUNTY_MAX);
    return entity;
}

Combatant engine::dom_clone(const Combatant& entity) {
    return entity;
}

i64 engine::dom_defense(const string& role) {
    if (role == "cowboy") return 2;
    if (role == "outlaw") return 1;
    if (role == "deputy") return 4;
    return 0;
}

string engine::dom_norm_role(const string& role) {
    string value = dom_lower(role);
    if (!dom_is_role(value)) {
        throw DomainError("ROLE");
    }
    return value;
}

string engine::dom_norm_weapon(const string& weapon) {
    string value = dom_lower(weapon);
    if (!dom_is_weapon(value)) {
        throw DomainError("WEAPON");
    }
    return value;
}
