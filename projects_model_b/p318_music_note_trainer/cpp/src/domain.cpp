#include "common.hpp"

namespace engine {

Status dom_parse_mode(const std::string& text, Mode& out) {
    if (text == "NOTE") {
        out = Mode::Note;
        return Status::Ok;
    }
    if (text == "INTERVAL") {
        out = Mode::Interval;
        return Status::Ok;
    }
    return Status::BadArg;
}

std::string dom_mode_label(Mode mode) {
    if (mode == Mode::Interval) {
        return "INTERVAL";
    }
    return "NOTE";
}

i64 dom_signature(const std::string& eid) {
    i64 total = 0;
    for (std::size_t index = 0; index < eid.size(); ++index) {
        total += static_cast<i64>(index + 1) * static_cast<i64>(eid[index]);
    }
    return total;
}

Exercise dom_build_exercise(const std::string& eid, Mode mode, i64 level, i64 seed) {
    Exercise exercise;
    exercise.eid = eid;
    exercise.mode = mode;
    exercise.level = level;
    exercise.seed = seed;
    exercise.signature = dom_signature(eid);
    return exercise;
}

i64 dom_expected_answer(const Exercise& exercise, i64 q) {
    i64 base = exercise.signature + exercise.seed;
    if (exercise.mode == Mode::Note) {
        return ((base + (q + 1) * 7 + exercise.level * 5) % 12) + 1;
    }
    return ((base + (q + 1) * 5 + exercise.level * 3) % 12) + 1;
}

i64 dom_accuracy_bp(i64 correct, i64 attempts) {
    if (attempts <= 0) {
        return 0;
    }
    return (10000 * correct) / attempts;
}

i64 dom_item_cap(const Exercise& exercise) {
    return kBaseItems + exercise.level;
}

}  // namespace engine
