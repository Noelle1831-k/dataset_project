#include "common.hpp"

namespace engine {

namespace {

std::string upper_copy(const std::string &raw) {
    std::string out = raw;
    for (char &ch : out) {
        ch = static_cast<char>(std::toupper(static_cast<unsigned char>(ch)));
    }
    return out;
}

}  // namespace

Planner::Planner(Registry &registry, Journal &journal) : reg_(registry), jrn_(journal) {}

std::vector<std::string> Planner::dispatch(const std::string &cmd, const Args &args) {
    if (cmd == "ADD") {
        return op_add(args);
    }
    if (cmd == "UPDATE") {
        return op_update(args);
    }
    if (cmd == "MOVE") {
        return op_move(args);
    }
    if (cmd == "REMOVE") {
        return op_remove(args);
    }
    if (cmd == "TICK") {
        return op_tick(args);
    }
    if (cmd == "FILTER") {
        return op_filter(args);
    }
    if (cmd == "INSPECT") {
        return op_inspect(args);
    }
    if (cmd == "LEADERBOARD") {
        return op_leaderboard(args);
    }
    if (cmd == "REPORT") {
        return op_report(args);
    }
    if (cmd == "ROLLBACK") {
        return op_rollback(args);
    }
    throw CliError{"UNKNOWN_CMD"};
}

std::vector<std::string> Planner::op_add(const Args &args) {
    Args a = lex_collect(args, {"id", "title", "prio", "est", "due"});
    lex_require(a, {"id", "title", "prio", "est", "due"});
    std::string id = lex_id(a.get("id"));
    std::string title = lex_title(a.get("title"));
    i64 prio = lex_int(a.get("prio"), 0, 10);
    i64 est = lex_int(a.get("est"), 1, 100);
    i64 due = lex_int(a.get("due"), 0, 10000);
    if (reg_.get(id) != nullptr) {
        throw CliError{"DUP_ID"};
    }
    if (reg_.size() >= MAX_TASKS) {
        throw CliError{"CAPACITY"};
    }
    jrn_.push(reg_, tick_);
    reg_.add(dom_make_task(id, title, prio, est, due));
    return {"OK ADD " + id + " tick=" + std::to_string(tick_)};
}

std::vector<std::string> Planner::op_update(const Args &args) {
    Args a = lex_collect(args, {"id", "prio", "est", "due", "title"});
    lex_require(a, {"id"});
    if (!a.has("prio") && !a.has("est") && !a.has("due") && !a.has("title")) {
        throw CliError{"MISSING_ARG"};
    }
    std::string id = lex_id(a.get("id"));
    Task *task = reg_.get(id);
    if (task == nullptr) {
        throw CliError{"NOT_FOUND"};
    }
    i64 new_prio = task->prio;
    i64 new_est = task->est;
    i64 new_due = task->due;
    std::string new_title = task->title;
    bool set_prio = false;
    bool set_est = false;
    bool set_due = false;
    bool set_title = false;
    if (a.has("prio")) {
        new_prio = lex_int(a.get("prio"), 0, 10);
        set_prio = true;
    }
    if (a.has("est")) {
        new_est = lex_int(a.get("est"), 1, 100);
        set_est = true;
    }
    if (a.has("due")) {
        new_due = lex_int(a.get("due"), 0, 10000);
        set_due = true;
    }
    if (a.has("title")) {
        new_title = lex_title(a.get("title"));
        set_title = true;
    }
    jrn_.push(reg_, tick_);
    if (set_prio) {
        task->prio = new_prio;
    }
    if (set_est) {
        task->est = new_est;
    }
    if (set_due) {
        task->due = new_due;
    }
    if (set_title) {
        task->title = new_title;
    }
    task->rev += 1;
    return {"OK UPDATE " + id + " rev=" + std::to_string(task->rev)};
}

std::vector<std::string> Planner::op_move(const Args &args) {
    Args a = lex_collect(args, {"id", "to"});
    lex_require(a, {"id", "to"});
    std::string id = lex_id(a.get("id"));
    std::string dst = upper_copy(a.get("to"));
    if (!dom_is_status(dst)) {
        throw CliError{"BAD_STATUS"};
    }
    Task *task = reg_.get(id);
    if (task == nullptr) {
        throw CliError{"NOT_FOUND"};
    }
    if (task->status == dst) {
        throw CliError{"SAME_STATUS"};
    }
    if (!dom_can_move(task->status, dst)) {
        throw CliError{"BAD_TRANSITION"};
    }
    jrn_.push(reg_, tick_);
    task->status = dst;
    task->rev += 1;
    return {"OK MOVE " + id + " " + dst};
}

std::vector<std::string> Planner::op_remove(const Args &args) {
    Args a = lex_collect(args, {"id"});
    lex_require(a, {"id"});
    std::string id = lex_id(a.get("id"));
    if (reg_.get(id) == nullptr) {
        throw CliError{"NOT_FOUND"};
    }
    jrn_.push(reg_, tick_);
    reg_.remove(id);
    return {"OK REMOVE " + id};
}

std::vector<std::string> Planner::op_tick(const Args &args) {
    Args a = lex_collect(args, {"n"});
    lex_require(a, {"n"});
    i64 step = lex_int(a.get("n"), 1, 1000);
    tick_ += step;
    return {"OK TICK tick=" + std::to_string(tick_) + " overdue=" + std::to_string(count_late())};
}

i64 Planner::count_late() const {
    i64 late = 0;
    for (const Task &task : reg_.tasks()) {
        if (dom_is_late(task, tick_)) {
            late += 1;
        }
    }
    return late;
}

std::vector<std::string> Planner::op_filter(const Args &args) {
    Args a = lex_collect(args, {"status", "prio_min", "due_max"});
    std::string status;
    bool has_status = false;
    if (a.has("status")) {
        status = upper_copy(a.get("status"));
        if (!dom_is_status(status)) {
            throw CliError{"BAD_STATUS"};
        }
        has_status = true;
    }
    i64 prio_min = 0;
    bool has_prio_min = false;
    if (a.has("prio_min")) {
        prio_min = lex_int(a.get("prio_min"), 0, 10);
        has_prio_min = true;
    }
    i64 due_max = 0;
    bool has_due_max = false;
    if (a.has("due_max")) {
        due_max = lex_int(a.get("due_max"), 0, 10000);
        has_due_max = true;
    }
    std::vector<Task> rows = srch_filter(reg_.tasks(),
                                         has_status ? &status : nullptr,
                                         has_prio_min ? &prio_min : nullptr,
                                         has_due_max ? &due_max : nullptr);
    std::vector<std::string> lines{"COUNT " + std::to_string(rows.size())};
    for (const Task &task : rows) {
        lines.push_back("TASK " + task.id + " " + task.status +
                        " prio=" + std::to_string(task.prio) +
                        " est=" + std::to_string(task.est) +
                        " due=" + std::to_string(task.due) +
                        " score=" + std::to_string(dom_score(task)));
    }
    return lines;
}

std::vector<std::string> Planner::op_inspect(const Args &args) {
    Args a = lex_collect(args, {"id"});
    lex_require(a, {"id"});
    std::string id = lex_id(a.get("id"));
    const Task *task = reg_.find(id);
    if (task == nullptr) {
        throw CliError{"NOT_FOUND"};
    }
    return {"TASK " + id + " " + task->status +
            " prio=" + std::to_string(task->prio) +
            " est=" + std::to_string(task->est) +
            " due=" + std::to_string(task->due) +
            " score=" + std::to_string(dom_score(*task)) +
            " rev=" + std::to_string(task->rev) +
            " title=" + task->title};
}

std::vector<std::string> Planner::op_leaderboard(const Args &args) {
    Args a = lex_collect(args, {"k"});
    lex_require(a, {"k"});
    i64 k = lex_int(a.get("k"), 1, 100);
    std::vector<Task> rows = srch_topk(reg_.tasks(), k);
    std::vector<std::string> lines{"COUNT " + std::to_string(rows.size())};
    for (std::size_t i = 0; i < rows.size(); ++i) {
        lines.push_back("RANK " + std::to_string(i + 1) + " " + rows[i].id +
                        " score=" + std::to_string(dom_score(rows[i])));
    }
    return lines;
}

std::vector<std::string> Planner::op_report(const Args &args) {
    lex_collect(args, {});
    return met_report(reg_, tick_);
}

std::vector<std::string> Planner::op_rollback(const Args &args) {
    Args a = lex_collect(args, {"n"});
    lex_require(a, {"n"});
    i64 count = lex_int(a.get("n"), 1, 1000);
    i64 restored = 0;
    i64 tick = 0;
    if (!jrn_.rollback(reg_, count, restored, tick)) {
        throw CliError{"EMPTY_JOURNAL"};
    }
    tick_ = tick;
    return {"OK ROLLBACK restored=" + std::to_string(restored) +
            " tick=" + std::to_string(tick_)};
}

}  // namespace engine
