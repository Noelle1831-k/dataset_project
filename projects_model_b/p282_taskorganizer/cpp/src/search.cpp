#include "common.hpp"
using namespace std;
using namespace engine;

static int number_field(const Args &args, const string &key, int lo, int hi, int fallback) {
    return args.count(key) ? lex_int(args.at(key), lo, hi) : fallback;
}

static bool order_before(const Task &left, const Task &right, const string &order) {
    int left_score = dom_score(left);
    int right_score = dom_score(right);
    if (order == "score" && left_score != right_score) return left_score > right_score;
    if (order == "pri" && left.pri != right.pri) return left.pri < right.pri;
    if (order == "start" && left.start != right.start) return left.start < right.start;
    if (order == "id" && left.id != right.id) return left.id < right.id;
    if (order != "id" && left.start != right.start) return left.start < right.start;
    return left.id < right.id;
}

vector<string> engine::srch_filter(const Registry &registry, const Args &args) {
    lex_ensure(args, {"status", "pri_min", "pri_max", "start_from", "start_to", "sort", "limit"});
    int pri_min = number_field(args, "pri_min", 1, 5, 1);
    int pri_max = number_field(args, "pri_max", 1, 5, 5);
    int start_from = number_field(args, "start_from", 0, 1000, 0);
    int start_to = number_field(args, "start_to", 0, 1000, 1000);
    int limit = number_field(args, "limit", 1, 20, 10);
    string order = args.count("sort") ? args.at("sort") : "score";
    if (order != "score" && order != "start" && order != "pri" && order != "id") throw CliError("SYNTAX");
    string status = args.count("status") ? args.at("status") : "";
    if (!status.empty() && status != "pending" && status != "done") throw CliError("SYNTAX");
    if (pri_min > pri_max || start_from > start_to) throw CliError("RANGE");
    vector<Task> picked;
    for (const auto &entry : registry.tasks) {
        const Task &task = entry.second;
        if (task.pri < pri_min || task.pri > pri_max) continue;
        if (task.start < start_from || task.start > start_to) continue;
        if (status == "pending" && task.done) continue;
        if (status == "done" && !task.done) continue;
        picked.push_back(task);
    }
    sort(picked.begin(), picked.end(), [&](const Task &a, const Task &b) {
        return order_before(a, b, order);
    });
    size_t count = min(picked.size(), static_cast<size_t>(limit));
    vector<string> lines;
    lines.push_back("RESULT count=" + to_string(count));
    for (size_t index = 0; index < count; ++index) lines.push_back(met_task_line(picked[index]));
    return lines;
}

vector<string> engine::srch_leaderboard(const Registry &registry, const Args &args) {
    lex_ensure(args, {"limit"});
    int limit = number_field(args, "limit", 1, 20, 10);
    vector<Task> picked;
    for (const auto &entry : registry.tasks) {
        if (!entry.second.done) picked.push_back(entry.second);
    }
    sort(picked.begin(), picked.end(), [](const Task &a, const Task &b) {
        return order_before(a, b, "score");
    });
    size_t count = min(picked.size(), static_cast<size_t>(limit));
    vector<string> lines;
    lines.push_back("LEADERBOARD count=" + to_string(count));
    for (size_t index = 0; index < count; ++index) {
        lines.push_back("RANK n=" + to_string(index + 1) + " id=" + picked[index].id +
                        " score=" + to_string(dom_score(picked[index])));
    }
    return lines;
}
