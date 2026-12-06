#include "app.hpp"

static bool matches(const Exercise &exercise, const std::string &muscle,
                    const std::string &equip, int floor) {
    if (muscle != "*" && exercise.muscle != muscle) {
        return false;
    }
    if (equip != "*" && exercise.equip != equip) {
        return false;
    }
    return exercise.intensity >= floor;
}

static bool rankedBefore(const Exercise *left, const Exercise *right) {
    if (left->intensity != right->intensity) {
        return left->intensity > right->intensity;
    }
    if (left->cal != right->cal) {
        return left->cal > right->cal;
    }
    return left->eid < right->eid;
}

std::vector<std::string> cmdFind(AppState &state, const std::vector<std::string> &args) {
    if (args.size() != 4) {
        return {"ERR ARG"};
    }
    if (args[1] != "*" && muscleRank(args[1]) >= static_cast<int>(MUSCLES.size())) {
        return {"ERR ARG"};
    }
    if (args[2] != "*" && equipIndex(args[2]) < 0) {
        return {"ERR ARG"};
    }
    int floor = 0;
    if (!parseInteger(args[3], 1, 5, floor)) {
        return {"ERR ARG"};
    }
    std::vector<Exercise *> rows;
    for (std::size_t i = 0; i < state.exercises.size(); ++i) {
        if (matches(state.exercises[i], args[1], args[2], floor)) {
            rows.push_back(&state.exercises[i]);
        }
    }
    std::sort(rows.begin(), rows.end(), rankedBefore);
    std::vector<std::string> lines;
    lines.push_back("FIND " + std::to_string(rows.size()));
    for (std::size_t i = 0; i < rows.size(); ++i) {
        Exercise *item = rows[i];
        lines.push_back("EX " + item->eid + " " + item->name + " " + item->muscle + " " +
                        item->equip + " " + std::to_string(item->duration) + " " +
                        std::to_string(item->intensity) + " " + std::to_string(item->cal));
    }
    return lines;
}
