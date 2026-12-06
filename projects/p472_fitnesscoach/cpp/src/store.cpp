#include "app.hpp"

Exercise *findEx(AppState &state, const std::string &eid) {
    for (std::size_t i = 0; i < state.exercises.size(); ++i) {
        if (state.exercises[i].eid == eid) {
            return &state.exercises[i];
        }
    }
    return nullptr;
}

User *findUser(AppState &state, const std::string &uid) {
    for (std::size_t i = 0; i < state.users.size(); ++i) {
        if (state.users[i].uid == uid) {
            return &state.users[i];
        }
    }
    return nullptr;
}

bool hasEquip(const User &user, const std::string &equip) {
    if (equip == "none") {
        return true;
    }
    int slot = equipIndex(equip);
    if (slot < 0) {
        return false;
    }
    return (user.equipMask & (1 << slot)) != 0;
}

void removeEx(AppState &state, const std::string &eid) {
    for (std::size_t i = 0; i < state.exercises.size(); ++i) {
        if (state.exercises[i].eid == eid) {
            state.exercises.erase(state.exercises.begin() + static_cast<std::ptrdiff_t>(i));
            return;
        }
    }
}
