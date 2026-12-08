#include "common.hpp"

namespace engine {

OperationEngine::OperationEngine(Registry& registry, JournalLog& journal)
    : registry_(registry), journal_(journal) {}

bool OperationEngine::apply_level_policy(Exercise& exercise) const {
    if (exercise.streak < kLevelUpStreak) {
        return false;
    }
    if (exercise.level >= kMaxLevel) {
        return false;
    }
    exercise.level += 1;
    exercise.streak = 0;
    exercise.level_ups += 1;
    return true;
}

Status OperationEngine::register_exercise(const std::string& eid, Mode mode, i64 level,
                                          i64 seed, std::vector<std::string>& out) {
    if (reg_has(registry_, eid)) {
        return Status::Duplicate;
    }
    Exercise exercise = dom_build_exercise(eid, mode, level, seed);
    Status status = reg_add(registry_, exercise);
    if (status != Status::Ok) {
        return status;
    }
    journal_.record_create(eid);
    std::ostringstream line;
    line << "OK REGISTER eid=" << eid << " mode=" << dom_mode_label(mode)
         << " level=" << level << " items=" << (kBaseItems + level);
    out.push_back(line.str());
    return Status::Ok;
}

Status OperationEngine::answer(const std::string& eid, i64 value, i64 latency,
                               std::vector<std::string>& out) {
    Exercise* exercise = reg_get(registry_, eid);
    if (exercise == nullptr) {
        return Status::NotFound;
    }
    i64 q = exercise->attempts;
    i64 expected = dom_expected_answer(*exercise, q);
    Exercise snapshot = *exercise;
    i64 latency_size = reg_latency_count(registry_);
    i64 hit = 0;
    exercise->attempts += 1;
    exercise->latency_total += latency;
    if (value == expected) {
        hit = 1;
        exercise->correct += 1;
        exercise->streak += 1;
        if (exercise->streak > exercise->best_streak) {
            exercise->best_streak = exercise->streak;
        }
        apply_level_policy(*exercise);
    } else {
        exercise->streak = 0;
    }
    reg_record_latency(registry_, latency);
    journal_.record_answer(eid, snapshot, latency_size);
    std::ostringstream line;
    line << "OK ANSWER eid=" << eid << " q=" << q << " expected=" << expected
         << " value=" << value << " correct=" << hit
         << " accuracy_bp=" << dom_accuracy_bp(exercise->correct, exercise->attempts)
         << " streak=" << exercise->streak << " level=" << exercise->level;
    out.push_back(line.str());
    return Status::Ok;
}

Status OperationEngine::rollback(i64 steps, std::vector<std::string>& out) {
    if (journal_.length() == 0) {
        return Status::Journal;
    }
    if (static_cast<std::size_t>(steps) > journal_.length()) {
        return Status::Journal;
    }
    i64 reverted = journal_.replay_rollback(registry_, steps);
    std::ostringstream line;
    line << "OK ROLLBACK reverted=" << reverted << " remaining="
         << static_cast<i64>(journal_.length());
    out.push_back(line.str());
    return Status::Ok;
}

}  // namespace engine
