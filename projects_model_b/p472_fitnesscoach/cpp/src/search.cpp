#include "common.hpp"
using namespace std;
using namespace engine;

namespace engine {
vector<string> render_search(const Registry &registry, const Line &line) {
    require_keys(line, {}, {"muscle", "level", "equip", "maxdur"});
    Muscle muscle = Muscle::Chest;
    bool any_muscle = true;
    if (const string *text = lookup(line, "muscle")) {
        if (*text != "ANY") {
            if (!muscle_from(*text, muscle)) throw CliError(Err::BadArg);
            any_muscle = false;
        }
    }
    i64 level = lookup(line, "level") ? parse_int(line, "level", 1, 5) : -1;
    Equip equip = Equip::None;
    bool has_equip = false;
    if (const string *text = lookup(line, "equip")) {
        if (!equip_from(*text, equip)) throw CliError(Err::BadArg);
        has_equip = true;
    }
    i64 maxdur = lookup(line, "maxdur") ? parse_int(line, "maxdur", 0, 200) : -1;
    vector<const Exercise *> picks;
    for (const auto &entry : registry.exercises) {
        const Exercise &exercise = entry.second;
        if (!any_muscle && exercise.muscle != muscle) continue;
        if (level >= 0 && exercise.level != level) continue;
        if (has_equip && exercise.equip != equip) continue;
        if (maxdur >= 0 && exercise.dur > maxdur) continue;
        picks.push_back(&exercise);
    }
    sort(picks.begin(), picks.end(), [](const Exercise *left, const Exercise *right) {
        if (left->level != right->level) return left->level < right->level;
        if (left->dur != right->dur) return left->dur < right->dur;
        return left->id < right->id;
    });
    vector<string> lines;
    for (const Exercise *exercise : picks) {
        lines.push_back("EX id=" + exercise->id + " name=" + exercise->name
                        + " muscle=" + muscle_name(exercise->muscle)
                        + " level=" + to_string(exercise->level)
                        + " equip=" + equip_name(exercise->equip)
                        + " dur=" + to_string(exercise->dur));
    }
    lines.push_back("OK SEARCH count=" + to_string(picks.size()));
    return lines;
}

vector<string> render_board(const Registry &registry, const Line &line) {
    require_keys(line, {"n"}, {"goal"});
    int limit = static_cast<int>(parse_int(line, "n", 1, 20));
    Goal goal = Goal::Strength;
    bool has_goal = false;
    if (const string *text = lookup(line, "goal")) {
        if (!goal_from(*text, goal)) throw CliError(Err::BadArg);
        has_goal = true;
    }
    vector<const Client *> rows;
    for (const auto &entry : registry.clients) {
        const Client &client = entry.second;
        if (client.total <= 0) continue;
        if (has_goal && client.goal != goal) continue;
        rows.push_back(&client);
    }
    sort(rows.begin(), rows.end(), [](const Client *left, const Client *right) {
        if (left->total != right->total) return left->total > right->total;
        if (left->count != right->count) return left->count > right->count;
        return left->id < right->id;
    });
    size_t take = min<size_t>(static_cast<size_t>(limit), rows.size());
    vector<string> lines;
    for (size_t i = 0; i < take; ++i) {
        const Client *client = rows[i];
        lines.push_back("RANK pos=" + to_string(i + 1) + " id=" + client->id
                        + " goal=" + goal_name(client->goal)
                        + " volume=" + to_string(client->total)
                        + " sessions=" + to_string(client->count));
    }
    lines.push_back("OK BOARD count=" + to_string(take)
                    + " volume=" + to_string(registry.total_volume()));
    return lines;
}
}
