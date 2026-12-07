#include "common.hpp"

using namespace std;

namespace engine {

Status status_for(i64 hp) {
    return hp > 0 ? Status::ACTIVE : Status::DOWN;
}

string status_text(Status status) {
    switch (status) {
        case Status::ACTIVE:
            return "ACTIVE";
        case Status::DOWN:
            return "DOWN";
    }
    return "DOWN";
}

string tier_for(i64 score) {
    if (score >= 200) {
        return "MASTER";
    }
    if (score >= 100) {
        return "JONIN";
    }
    if (score >= 50) {
        return "CHUNIN";
    }
    return "GENIN";
}

int tier_rank(i64 score) {
    int rank = 0;
    if (score >= 50) {
        rank = 1;
    }
    if (score >= 100) {
        rank = 2;
    }
    if (score >= 200) {
        rank = 3;
    }
    return rank;
}

Ninja make_ninja(const string& ident, const string& name,
                 i64 hp, i64 stamina, i64 stealth) {
    Ninja ninja;
    ninja.ident = ident;
    ninja.name = name;
    ninja.hp = hp;
    ninja.stamina = stamina;
    ninja.stealth = stealth;
    ninja.score = 0;
    ninja.missions = 0;
    ninja.status = status_for(hp);
    return ninja;
}

Ninja clone_ninja(const Ninja& ninja) {
    Ninja copy;
    copy.ident = ninja.ident;
    copy.name = ninja.name;
    copy.hp = ninja.hp;
    copy.stamina = ninja.stamina;
    copy.stealth = ninja.stealth;
    copy.score = ninja.score;
    copy.missions = ninja.missions;
    copy.status = ninja.status;
    return copy;
}

}  // namespace engine
