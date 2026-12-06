#include "app.hpp"

long long awarded_points(int base, int score) {
    long long value = static_cast<long long>(base) * score / 100;
    if (score >= 90) {
        value += 5;
    }
    if (score < 50) {
        value = value / 2;
    }
    return value;
}

std::vector<std::string> cmd_user(State &st, std::vector<UndoEntry> &stack,
                                  const std::vector<std::string> &args) {
    if (!has_args(args, 2)) {
        return std::vector<std::string>{"ERR ARGS"};
    }
    if (!is_ident(args[0])) {
        return std::vector<std::string>{"ERR ID"};
    }
    long long level = 0;
    if (!parse_int(args[1], level) || !in_range(level, 1, 10)) {
        return std::vector<std::string>{"ERR LEVEL"};
    }
    if (find_user(st, args[0]) != NULL) {
        return std::vector<std::string>{"ERR USER_EXISTS"};
    }
    add_user(st, args[0], static_cast<int>(level));
    record_undo(stack, UNDO_USER, args[0], 0);
    return std::vector<std::string>{"OK USER " + args[0] + " " + std::to_string(level)};
}

std::vector<std::string> cmd_exercise(State &st, std::vector<UndoEntry> &stack,
                                      const std::vector<std::string> &args) {
    if (!has_args(args, 3)) {
        return std::vector<std::string>{"ERR ARGS"};
    }
    if (!is_ident(args[0])) {
        return std::vector<std::string>{"ERR ID"};
    }
    int skill = skill_index(args[1]);
    if (skill < 0) {
        return std::vector<std::string>{"ERR SKILL"};
    }
    long long difficulty = 0;
    if (!parse_int(args[2], difficulty) || !in_range(difficulty, 1, 5)) {
        return std::vector<std::string>{"ERR DIFF"};
    }
    if (find_exercise(st, args[0]) != NULL) {
        return std::vector<std::string>{"ERR EX_EXISTS"};
    }
    add_exercise(st, args[0], skill, static_cast<int>(difficulty));
    record_undo(stack, UNDO_EXERCISE, args[0], 0);
    return std::vector<std::string>{"OK EXERCISE " + args[0] + " " +
                                    skill_name(skill) + " " +
                                    std::to_string(difficulty)};
}

std::vector<std::string> cmd_log(State &st, std::vector<UndoEntry> &stack,
                                 const std::vector<std::string> &args) {
    if (!has_args(args, 3)) {
        return std::vector<std::string>{"ERR ARGS"};
    }
    if (!is_ident(args[0]) || !is_ident(args[1])) {
        return std::vector<std::string>{"ERR ID"};
    }
    User *user = find_user(st, args[0]);
    if (user == NULL) {
        return std::vector<std::string>{"ERR UNKNOWN_USER"};
    }
    Exercise *ex = find_exercise(st, args[1]);
    if (ex == NULL) {
        return std::vector<std::string>{"ERR UNKNOWN_EX"};
    }
    long long score_value = 0;
    if (!parse_int(args[2], score_value) || !in_range(score_value, 0, 100)) {
        return std::vector<std::string>{"ERR SCORE"};
    }
    int score = static_cast<int>(score_value);
    long long gain = awarded_points(ex->base, score);
    user->attempts += 1;
    user->points += gain;
    user->score_sum += score;
    if (score > user->best) {
        user->best = score;
    }
    SkillSlot &slot = user->skills[ex->skill];
    slot.attempts += 1;
    slot.points += static_cast<int>(gain);
    slot.score_sum += score;
    LogRecord rec;
    rec.uid = user->uid;
    rec.eid = ex->eid;
    rec.skill = ex->skill;
    rec.score = score;
    rec.awarded = gain;
    append_log(st, rec);
    record_undo(stack, UNDO_LOG, user->uid, 0);
    std::vector<std::string> lines;
    lines.push_back("LOG " + user->uid + " " + ex->eid + " " +
                    std::to_string(gain) + " " + std::to_string(user->points));
    if (user->goal > 0 && user->points >= user->goal) {
        lines.push_back("GOAL_MET " + user->uid + " " + std::to_string(user->points));
    }
    return lines;
}

std::vector<std::string> cmd_goal(State &st, std::vector<UndoEntry> &stack,
                                  const std::vector<std::string> &args) {
    if (!has_args(args, 2)) {
        return std::vector<std::string>{"ERR ARGS"};
    }
    if (!is_ident(args[0])) {
        return std::vector<std::string>{"ERR ID"};
    }
    long long target = 0;
    if (!parse_int(args[1], target) || !in_range(target, 0, 100000)) {
        return std::vector<std::string>{"ERR GOAL"};
    }
    User *user = find_user(st, args[0]);
    if (user == NULL) {
        return std::vector<std::string>{"ERR UNKNOWN_USER"};
    }
    int previous = user->goal;
    user->goal = static_cast<int>(target);
    record_undo(stack, UNDO_GOAL, user->uid, previous);
    return std::vector<std::string>{"OK GOAL " + user->uid + " " + std::to_string(target)};
}
