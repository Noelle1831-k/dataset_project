#include "common.hpp"

using namespace std;

namespace engine {

static const map<string, pair<i64, i64>> LIMITS = {
    {"sides", make_pair(2, 100)},
    {"count", make_pair(1, 10)},
    {"seed", make_pair(0, 2147483646)},
    {"threshold", make_pair(0, 2000)},
};

Status Engine::init(const vector<Token> &args, vector<string> &out) {
    map<string, i64> values;
    Status status = Status::Ok;
    if (!collect(args, LIMITS, map<string, i64>(), values, status)) {
        return status;
    }
    Config next;
    if (values.count("sides") > 0) {
        next.sides = values["sides"];
    }
    if (values.count("count") > 0) {
        next.count = values["count"];
    }
    if (values.count("seed") > 0) {
        next.seed = values["seed"];
    }
    if (values.count("threshold") > 0) {
        next.threshold = values["threshold"];
    }
    cfg = next;
    rng = cfg.seed > 0 ? cfg.seed : 1;
    streak = 0;
    registry = Registry();
    journal = Journal();
    ready = true;
    out.push_back("OK INIT SIDES=" + to_string(cfg.sides) + " COUNT=" + to_string(cfg.count) +
                  " SEED=" + to_string(cfg.seed) + " THRESH=" + to_string(cfg.threshold));
    return Status::Ok;
}

vector<string> Engine::checkAlert(const Roll &roll) {
    vector<string> lines;
    if (cfg.threshold <= 0 || roll.sum < cfg.threshold) {
        streak = 0;
        return lines;
    }
    streak += 1;
    lines.push_back("ALERT ID=" + to_string(roll.id) + " SUM=" + to_string(roll.sum));
    if (streak == 3) {
        lines.push_back("ALERT STREAK=3");
    }
    return lines;
}

Status Engine::roll(const vector<Token> &args, vector<string> &out) {
    if (!ready) {
        return Status::State;
    }
    map<string, pair<i64, i64>> spec = {{"n", make_pair(static_cast<i64>(1), static_cast<i64>(50))}};
    map<string, i64> defaults = {{"n", 1}};
    map<string, i64> values;
    Status status = Status::Ok;
    if (!collect(args, spec, defaults, values, status)) {
        return status;
    }
    const i64 repeats = values["n"];
    if (registry.size() + repeats > 2048) {
        return Status::Range;
    }
    for (i64 r = 0; r < repeats; ++r) {
        vector<i64> faces;
        for (i64 d = 0; d < cfg.count; ++d) {
            Step step = advance(rng, cfg.sides);
            rng = step.state;
            faces.push_back(step.face);
        }
        Roll record = registry.insert(faces);
        journal.record(record);
        string csv;
        for (size_t i = 0; i < faces.size(); ++i) {
            if (i > 0) {
                csv += ",";
            }
            csv += to_string(faces[i]);
        }
        out.push_back("ROLL ID=" + to_string(record.id) + " D=" + csv +
                      " SUM=" + to_string(record.sum) + " SCORE=" + to_string(record.score));
        vector<string> alerts = checkAlert(record);
        out.insert(out.end(), alerts.begin(), alerts.end());
    }
    return Status::Ok;
}

Status Engine::evaluate(const vector<Token> &args, vector<string> &out) {
    if (!ready) {
        return Status::State;
    }
    if (registry.size() == 0) {
        return Status::Empty;
    }
    map<string, pair<i64, i64>> spec = {{"id", make_pair(static_cast<i64>(1), static_cast<i64>(2147483646))}};
    map<string, i64> values;
    Status status = Status::Ok;
    if (!collect(args, spec, map<string, i64>(), values, status)) {
        return status;
    }
    const i64 rollId = values.count("id") > 0 ? values["id"] : journal.lastId();
    const Roll *record = registry.get(rollId);
    if (record == nullptr) {
        return Status::NotFound;
    }
    out.push_back("EVAL ID=" + to_string(record->id) + " SUM=" + to_string(record->sum) +
                  " MIN=" + to_string(record->minv) + " MAX=" + to_string(record->maxv) +
                  " DISTINCT=" + to_string(record->distinct) + " STRAIGHT=" + to_string(record->straight) +
                  " UNIFORM=" + to_string(record->uniform) + " SCORE=" + to_string(record->score));
    return Status::Ok;
}

Status Engine::undo(const vector<Token> &args, vector<string> &out) {
    if (!ready) {
        return Status::State;
    }
    map<string, pair<i64, i64>> spec = {{"n", make_pair(static_cast<i64>(1), static_cast<i64>(50))}};
    map<string, i64> defaults = {{"n", 1}};
    map<string, i64> values;
    Status status = Status::Ok;
    if (!collect(args, spec, defaults, values, status)) {
        return status;
    }
    const i64 amount = values["n"];
    if (amount > journal.depth()) {
        return Status::Empty;
    }
    journal.rollback(amount, registry);
    streak = 0;
    out.push_back("UNDO N=" + to_string(amount) + " LEFT=" + to_string(registry.size()));
    return Status::Ok;
}

}
