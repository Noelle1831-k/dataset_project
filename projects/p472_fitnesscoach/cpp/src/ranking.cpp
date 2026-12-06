#include "app.hpp"

std::vector<Exercise *> eligiblePool(AppState &state, User &user) {
    std::vector<Exercise *> pool;
    for (std::size_t i = 0; i < state.exercises.size(); ++i) {
        Exercise *exercise = &state.exercises[i];
        if (exercise->intensity > user.level + 1) {
            continue;
        }
        if (!hasEquip(user, exercise->equip)) {
            continue;
        }
        pool.push_back(exercise);
    }
    return pool;
}

static bool better(const Exercise *left, const Exercise *right) {
    if (left->intensity != right->intensity) {
        return left->intensity > right->intensity;
    }
    if (left->cal != right->cal) {
        return left->cal > right->cal;
    }
    return left->eid < right->eid;
}

static Exercise *pickBest(const std::vector<Exercise *> &pool, const std::string &muscle,
                          int remaining, const std::vector<Exercise *> &chosen) {
    Exercise *best = nullptr;
    for (std::size_t i = 0; i < pool.size(); ++i) {
        Exercise *exercise = pool[i];
        if (exercise->muscle != muscle || exercise->duration > remaining) {
            continue;
        }
        bool used = false;
        for (std::size_t j = 0; j < chosen.size(); ++j) {
            if (chosen[j]->eid == exercise->eid) {
                used = true;
                break;
            }
        }
        if (used) {
            continue;
        }
        if (best == nullptr || better(exercise, best)) {
            best = exercise;
        }
    }
    return best;
}

static bool parseLimit(const std::string &text, int &out) {
    if (text.empty()) {
        return false;
    }
    int value = 0;
    for (std::size_t i = 0; i < text.size(); ++i) {
        if (text[i] < '0' || text[i] > '9') {
            return false;
        }
        value = value * 10 + (text[i] - '0');
    }
    if (value < 1 || value > 12) {
        return false;
    }
    out = value;
    return true;
}

std::vector<std::string> cmdPlan(AppState &state, const std::vector<std::string> &args) {
    if (args.size() != 3) {
        return {"ERR ARG"};
    }
    User *user = findUser(state, args[1]);
    if (user == nullptr) {
        return {"ERR NOUSER"};
    }
    int limit = 0;
    if (!parseLimit(args[2], limit)) {
        return {"ERR ARG"};
    }
    std::vector<Exercise *> pool = eligiblePool(state, *user);
    std::vector<Exercise *> chosen;
    int remaining = user->maxDuration;
    int calories = 0;
    while (static_cast<int>(chosen.size()) < limit) {
        bool added = false;
        for (std::size_t i = 0; i < MUSCLES.size(); ++i) {
            if (static_cast<int>(chosen.size()) >= limit) {
                break;
            }
            Exercise *best = pickBest(pool, MUSCLES[i], remaining, chosen);
            if (best == nullptr) {
                continue;
            }
            chosen.push_back(best);
            remaining -= best->duration;
            calories += best->duration * best->cal;
            added = true;
        }
        if (!added) {
            break;
        }
    }
    if (chosen.empty()) {
        return {"ERR EMPTY"};
    }
    int total = 0;
    for (std::size_t i = 0; i < chosen.size(); ++i) {
        total += chosen[i]->duration;
    }
    std::vector<std::string> lines;
    lines.push_back("PLAN " + user->uid + " " + std::to_string(chosen.size()) + " " +
                    std::to_string(total) + " " + std::to_string(calories));
    for (std::size_t i = 0; i < chosen.size(); ++i) {
        Exercise *item = chosen[i];
        lines.push_back("ITEM " + std::to_string(i + 1) + " " + item->eid + " " + item->muscle +
                        " " + std::to_string(item->duration) + " " +
                        std::to_string(item->duration * item->cal));
    }
    return lines;
}
