#include "common.hpp"

using namespace std;
using namespace engine;

namespace {
vector<string> failure(Status status) {
    return {error_line(status)};
}
}  // namespace

engine::OperationEngine::OperationEngine(Registry &registry, Journal &journal)
    : registry_(registry), journal_(journal) {}

vector<string> engine::OperationEngine::track(const vector<string> &tokens) {
    const set<string> allowed = {"id", "topic", "category", "sentiment",
                                 "reach", "engagement"};
    map<string, string> pairs;
    Status status = parse_pairs(tokens, allowed, pairs);
    if (status != Status::Ok) return failure(status);
    Entity entity;
    status = make_trend(pairs, entity);
    if (status != Status::Ok) return failure(status);
    status = reg_add(registry_, entity);
    if (status != Status::Ok) return failure(status);
    jrn_record_add(journal_, entity.id);
    return {"OK TRACKED id=" + entity.id + " score=" + to_string(trend_score(entity))};
}

vector<string> engine::OperationEngine::update(const vector<string> &tokens) {
    const set<string> allowed = {"id", "topic", "category", "sentiment",
                                 "reach", "engagement"};
    map<string, string> pairs;
    Status status = parse_pairs(tokens, allowed, pairs);
    if (status != Status::Ok) return failure(status);
    if (pairs.count("id") == 0) return failure(Status::BadArg);
    const Entity *current = reg_find(registry_, pairs["id"]);
    if (current == nullptr) return failure(Status::NotFound);
    if (pairs.size() == 1) return failure(Status::BadArg);
    Entity revised;
    status = change_trend(*current, pairs, revised);
    if (status != Status::Ok) return failure(status);
    jrn_record_before(journal_, *current);
    reg_put(registry_, revised);
    return {"OK UPDATED id=" + revised.id + " score=" + to_string(trend_score(revised))};
}

vector<string> engine::OperationEngine::remove(const vector<string> &tokens) {
    const set<string> allowed = {"id"};
    map<string, string> pairs;
    Status status = parse_pairs(tokens, allowed, pairs);
    if (status != Status::Ok) return failure(status);
    if (pairs.count("id") == 0) return failure(Status::BadArg);
    Entity removed;
    if (!reg_remove(registry_, pairs["id"], removed)) return failure(Status::NotFound);
    jrn_record_before(journal_, removed);
    return {"OK REMOVED id=" + removed.id};
}

vector<string> engine::OperationEngine::rollback(const vector<string> &tokens) {
    const set<string> allowed = {"steps"};
    map<string, string> pairs;
    Status status = parse_pairs(tokens, allowed, pairs);
    if (status != Status::Ok) return failure(status);
    i64 steps = 1;
    if (pairs.count("steps") != 0) {
        status = parse_int(pairs["steps"], 1, 50, steps);
        if (status != Status::Ok) return failure(status);
    }
    if (jrn_size(journal_) == 0) return failure(Status::Empty);
    const i64 applied = jrn_rollback(registry_, journal_, steps);
    return {"OK ROLLBACK applied=" + to_string(applied)
            + " size=" + to_string(reg_count(registry_))};
}

vector<string> engine::ops_track(OperationEngine &engine, const vector<string> &tokens) {
    return engine.track(tokens);
}

vector<string> engine::ops_update(OperationEngine &engine, const vector<string> &tokens) {
    return engine.update(tokens);
}

vector<string> engine::ops_remove(OperationEngine &engine, const vector<string> &tokens) {
    return engine.remove(tokens);
}

vector<string> engine::ops_rollback(OperationEngine &engine, const vector<string> &tokens) {
    return engine.rollback(tokens);
}
