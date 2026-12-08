#include "common.hpp"

namespace engine {

OperationEngine::OperationEngine(Registry& registry, JournalLog& journal)
    : registry_(registry), journal_(journal) {}

std::vector<std::string> OperationEngine::task(const Pairs& pairs) {
    if (!has_keys(pairs, {"mode", "id"},
                  {"mode", "id", "title", "priority", "estimate", "deadline"})) {
        return {"ERR SYNTAX"};
    }
    const std::string& mode = pairs.at("mode");
    const std::string& task_id = pairs.at("id");
    if ((mode != "add" && mode != "update" && mode != "remove") ||
        !valid_id(task_id)) {
        return {"ERR BAD_ARG"};
    }

    if (mode == "add") {
        if (!contains_key(pairs, "title") || !contains_key(pairs, "priority") ||
            !contains_key(pairs, "estimate") || !contains_key(pairs, "deadline")) {
            return {"ERR SYNTAX"};
        }
        if (registry_.get_task(task_id) != nullptr) {
            return {"ERR EXISTS"};
        }
        const std::string& title = pairs.at("title");
        const auto priority = parse_bounded_int(pairs.at("priority"), 1, 5);
        const auto estimate = parse_bounded_int(pairs.at("estimate"), 1, 480);
        const auto deadline = parse_bounded_int(pairs.at("deadline"), 1, 365);
        if (!valid_title(title) || !priority || !estimate || !deadline) {
            return {"ERR BAD_ARG"};
        }
        journal_.record(registry_);
        registry_.add_task(make_task(task_id, title, *priority, *estimate,
                                     *deadline));
        return {"OK TASK ADD " + task_id};
    }

    Task* existing = registry_.get_task(task_id);
    if (existing == nullptr) {
        return {"ERR NOT_FOUND"};
    }
    if (mode == "remove") {
        if (pairs.size() != 2) {
            return {"ERR SYNTAX"};
        }
        journal_.record(registry_);
        registry_.remove_task(task_id);
        return {"OK TASK REMOVE " + task_id};
    }

    if (pairs.size() == 2) {
        return {"ERR SYNTAX"};
    }
    const bool has_title = contains_key(pairs, "title");
    const bool has_priority = contains_key(pairs, "priority");
    const bool has_estimate = contains_key(pairs, "estimate");
    const bool has_deadline = contains_key(pairs, "deadline");
    if (has_title && !valid_title(pairs.at("title"))) {
        return {"ERR BAD_ARG"};
    }
    const auto priority = has_priority
        ? parse_bounded_int(pairs.at("priority"), 1, 5) : std::nullopt;
    const auto estimate = has_estimate
        ? parse_bounded_int(pairs.at("estimate"), 1, 480) : std::nullopt;
    const auto deadline = has_deadline
        ? parse_bounded_int(pairs.at("deadline"), 1, 365) : std::nullopt;
    if ((has_priority && !priority) || (has_estimate && !estimate) ||
        (has_deadline && !deadline)) {
        return {"ERR BAD_ARG"};
    }

    journal_.record(registry_);
    if (has_title) {
        existing->title = pairs.at("title");
    }
    if (has_priority) {
        existing->priority = *priority;
    }
    if (has_estimate) {
        existing->estimate = *estimate;
    }
    if (has_deadline) {
        existing->deadline = *deadline;
    }
    return {"OK TASK UPDATE " + task_id};
}

std::vector<std::string> OperationEngine::slot(const Pairs& pairs) {
    if (!has_keys(pairs, {"id", "start", "minutes"},
                  {"id", "start", "minutes"})) {
        return {"ERR SYNTAX"};
    }
    const std::string& task_id = pairs.at("id");
    const auto start = parse_bounded_int(pairs.at("start"), 0, kMaxSlotStart);
    const auto minutes = parse_bounded_int(pairs.at("minutes"), 1,
                                           kMaxSlotMinutes);
    if (!valid_id(task_id) || !start || !minutes ||
        *start + *minutes > kDayMinutes) {
        return {"ERR BAD_ARG"};
    }
    if (registry_.get_task(task_id) == nullptr) {
        return {"ERR NOT_FOUND"};
    }
    if (registry_.slots.size() >=
        static_cast<std::size_t>(kMaxSlotsCapacity)) {
        return {"ERR CAPACITY"};
    }
    Slot* conflicting = registry_.overlap(*start, *start + *minutes);
    if (conflicting != nullptr) {
        return {"ERR CONFLICT " + conflicting->task_id};
    }
    journal_.record(registry_);
    registry_.add_slot(make_slot(task_id, *start, *minutes));
    return {"OK SLOT " + task_id + " start=" + std::to_string(*start) +
            " end=" + std::to_string(*start + *minutes)};
}

std::vector<std::string> OperationEngine::progress(const Pairs& pairs) {
    if (!has_keys(pairs, {"id", "minutes"}, {"id", "minutes"})) {
        return {"ERR SYNTAX"};
    }
    const std::string& task_id = pairs.at("id");
    const auto minutes = parse_bounded_int(pairs.at("minutes"), 1, 480);
    Task* existing = registry_.get_task(task_id);
    if (!valid_id(task_id) || !minutes) {
        return {"ERR BAD_ARG"};
    }
    if (existing == nullptr) {
        return {"ERR NOT_FOUND"};
    }
    if (existing->status() == Status::DONE) {
        return {"ERR STATE"};
    }
    journal_.record(registry_);
    existing->done += *minutes;
    return {"OK PROGRESS " + task_id + " done=" +
            std::to_string(existing->done) + " status=" +
            status_name(existing->status())};
}

std::vector<std::string> OperationEngine::habit(const Pairs& pairs) {
    if (!has_keys(pairs, {"id", "target", "action"},
                  {"id", "target", "action"})) {
        return {"ERR SYNTAX"};
    }
    const std::string& habit_id = pairs.at("id");
    const auto target = parse_bounded_int(pairs.at("target"), 1, 30);
    const std::string& raw_action = pairs.at("action");
    HabitAction action = HabitAction::CHECK;
    const bool action_ok = raw_action == "check" || raw_action == "skip";
    if (raw_action == "skip") {
        action = HabitAction::SKIP;
    }
    if (!valid_id(habit_id) || !target || !action_ok) {
        return {"ERR BAD_ARG"};
    }

    journal_.record(registry_);
    Habit* entity = registry_.habit(habit_id);
    if (entity == nullptr) {
        Habit fresh;
        fresh.id = habit_id;
        fresh.target = *target;
        registry_.habits[habit_id] = fresh;
        entity = registry_.habit(habit_id);
    }
    entity->target = *target;
    entity->record(action);
    return {"OK HABIT " + habit_id + " checks=" +
            std::to_string(entity->checks) + " streak=" +
            std::to_string(entity->streak) + " best=" +
            std::to_string(entity->best)};
}

std::vector<std::string> OperationEngine::rollback(const Pairs& pairs) {
    if (!has_keys(pairs, {"steps"}, {"steps"})) {
        return {"ERR SYNTAX"};
    }
    const auto steps = parse_bounded_int(pairs.at("steps"), 1, 50);
    if (!steps) {
        return {"ERR BAD_ARG"};
    }
    if (!journal_.undo(registry_, *steps)) {
        return {"ERR EMPTY"};
    }
    return {"OK ROLLBACK " + std::to_string(*steps) +
            " history=" + std::to_string(journal_.depth())};
}

}  // namespace engine
