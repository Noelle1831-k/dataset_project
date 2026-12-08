#include "common.hpp"

using namespace std;

namespace engine {
namespace {

vector<string> fail(const string &code) {
    return vector<string>{"ERR " + code};
}

bool has_key(const map<string, string> &pairs, const string &key) {
    return pairs.find(key) != pairs.end();
}

i64 field_value(const Challenge &challenge, const string &field) {
    if (field == "score") {
        return score_of(challenge);
    }
    if (field == "missions") {
        return mission_count(challenge);
    }
    if (field == "targets") {
        return mission_targets(challenge);
    }
    if (field == "players") {
        return challenge.players;
    }
    if (field == "difficulty") {
        return challenge.difficulty;
    }
    if (field == "resources") {
        return challenge.resources;
    }
    return 0;
}

bool passes(i64 actual, const string &op, i64 expected) {
    if (op == "lt") {
        return actual < expected;
    }
    if (op == "lte") {
        return actual <= expected;
    }
    if (op == "gt") {
        return actual > expected;
    }
    if (op == "gte") {
        return actual >= expected;
    }
    return actual == expected;
}

}  // namespace

vector<string> filter_command(const Registry &registry,
                              const map<string, string> &pairs) {
    vector<string> allowed = {"field", "op", "value", "board", "sort", "limit"};
    if (!no_extra_keys(pairs, allowed) || !has_key(pairs, "field") ||
        !has_key(pairs, "op") || !has_key(pairs, "value")) {
        return fail("ARG");
    }
    string field;
    string code;
    if (!word_field(pairs, "field",
                    {"players", "difficulty", "resources", "missions", "targets", "score"},
                    field, code)) {
        return fail(code);
    }
    string op;
    if (!word_field(pairs, "op", {"lt", "lte", "gt", "gte", "eq"}, op, code)) {
        return fail(code);
    }
    i64 wanted = 0;
    if (!int_field(pairs, "value", -100000, 100000, wanted, code)) {
        return fail(code);
    }
    string board;
    bool has_board = has_key(pairs, "board");
    if (has_board && !word_field(pairs, "board", kBoards, board, code, false)) {
        return fail(code);
    }
    string order = "score";
    bool has_order = has_key(pairs, "sort");
    if (has_order && !word_field(pairs, "sort",
                                 {"id", "players", "difficulty", "resources",
                                  "missions", "targets", "score"}, order, code, false)) {
        return fail(code);
    }
    i64 limit = 10;
    bool has_limit = has_key(pairs, "limit");
    if (has_limit && !int_field(pairs, "limit", 1, 50, limit, code, false)) {
        return fail(code);
    }
    vector<const Challenge *> rows;
    for (const Challenge *challenge : registry.all()) {
        if (has_board && challenge->board != board) {
            continue;
        }
        if (passes(field_value(*challenge, field), op, wanted)) {
            rows.push_back(challenge);
        }
    }
    sort(rows.begin(), rows.end(), [&order](const Challenge *a, const Challenge *b) {
        if (order == "id") {
            return a->cid < b->cid;
        }
        i64 left = field_value(*a, order);
        i64 right = field_value(*b, order);
        if (left != right) {
            return left > right;
        }
        return a->cid < b->cid;
    });
    size_t take = rows.size() < static_cast<size_t>(limit)
                      ? rows.size()
                      : static_cast<size_t>(limit);
    vector<string> lines = {"OK FILTER count=" + to_string(take)};
    for (size_t i = 0; i < take; ++i) {
        lines.push_back(render_row(*rows[i], score_of(*rows[i])));
    }
    return lines;
}

vector<string> leaderboard_command(const Registry &registry,
                                   const map<string, string> &pairs) {
    vector<string> allowed = {"k", "board"};
    if (!no_extra_keys(pairs, allowed)) {
        return fail("ARG");
    }
    i64 k = 0;
    string code;
    if (!int_field(pairs, "k", 1, 10, k, code)) {
        return fail(code);
    }
    string board;
    bool has_board = has_key(pairs, "board");
    if (has_board && !word_field(pairs, "board", kBoards, board, code, false)) {
        return fail(code);
    }
    vector<const Challenge *> eligible;
    for (const Challenge *challenge : registry.all()) {
        if (has_board && challenge->board != board) {
            continue;
        }
        eligible.push_back(challenge);
    }
    sort(eligible.begin(), eligible.end(),
         [](const Challenge *a, const Challenge *b) {
             i64 left = score_of(*a);
             i64 right = score_of(*b);
             if (left != right) {
                 return left > right;
             }
             i64 left_missions = mission_count(*a);
             i64 right_missions = mission_count(*b);
             if (left_missions != right_missions) {
                 return left_missions > right_missions;
             }
             i64 left_targets = mission_targets(*a);
             i64 right_targets = mission_targets(*b);
             if (left_targets != right_targets) {
                 return left_targets > right_targets;
             }
             return a->cid < b->cid;
         });
    size_t take = eligible.size() < static_cast<size_t>(k)
                      ? eligible.size()
                      : static_cast<size_t>(k);
    vector<i64> scores;
    vector<string> lines = {"OK LEADERBOARD count=" + to_string(take)};
    for (size_t i = 0; i < take; ++i) {
        i64 value = score_of(*eligible[i]);
        scores.push_back(value);
        lines.push_back("RANK " + to_string(i + 1) + " id=" + eligible[i]->cid +
                        " score=" + to_string(value) + " tier=" + tier_of(value));
    }
    lines.push_back(render_summary(scores));
    return lines;
}

}  // namespace engine
