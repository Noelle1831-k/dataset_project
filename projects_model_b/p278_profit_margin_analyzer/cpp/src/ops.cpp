#include "common.hpp"

using namespace std;
using namespace engine;

static Outcome failure(const string &error) {
    Outcome result;
    result.lines.push_back(error);
    return result;
}

static Outcome success(const string &line) {
    Outcome result;
    result.lines.push_back(line);
    return result;
}

static string renderEntity(const string &prefix, const Entity &entity) {
    return prefix + " id=" + entity.id +
           " revenue=" + to_string(entity.revenue) +
           " cost=" + to_string(entity.cost) +
           " profit=" + to_string(entity.profit()) +
           " margin_bps=" + to_string(entity.bps()) +
           " grade=" + entity.grade() +
           " alert=" + entity.alert();
}

static string resolveId(const map<string, string> &params, string &error) {
    const auto found = params.find("id");
    if (found == params.end() || !validId(found->second)) {
        error = statusText(Status::BadArg);
        return "";
    }
    return found->second;
}

Outcome engine::opsRegister(Registry &registry, JournalLog &journal,
                            const map<string, string> &params) {
    string error;
    if (lexEnsureKeys(params, {"id", "revenue", "cost"}, error) != Status::Ok) {
        return failure(error);
    }
    const string id = resolveId(params, error);
    if (!error.empty()) {
        return failure(error);
    }
    i64 revenue = 0;
    i64 cost = 0;
    if (lexReadInt(params, "revenue", 0, true, 0, MAX_AMOUNT, revenue, error) != Status::Ok) {
        return failure(error);
    }
    if (lexReadInt(params, "cost", 0, true, 0, MAX_AMOUNT, cost, error) != Status::Ok) {
        return failure(error);
    }
    if (registry.contains(id)) {
        return failure(statusText(Status::Duplicate));
    }
    if (registry.count() >= MAX_ENTITIES) {
        return failure(statusText(Status::Capacity));
    }
    const Entity entity = buildEntity(id, revenue, cost);
    registry.add(entity);
    journal.recordRegister(entity);
    return success(renderEntity("OK REGISTER", entity));
}

Outcome engine::opsUpdate(Registry &registry, JournalLog &journal,
                          const map<string, string> &params) {
    string error;
    if (lexEnsureKeys(params, {"id", "revenue", "cost"}, error) != Status::Ok) {
        return failure(error);
    }
    const string id = resolveId(params, error);
    if (!error.empty()) {
        return failure(error);
    }
    if (params.find("revenue") == params.end() && params.find("cost") == params.end()) {
        return failure(statusText(Status::BadArg));
    }
    const Entity *current = registry.find(id);
    if (current == nullptr) {
        return failure(statusText(Status::NotFound));
    }
    i64 revenue = current->revenue;
    i64 cost = current->cost;
    if (lexReadInt(params, "revenue", current->revenue, false, 0, MAX_AMOUNT,
                   revenue, error) != Status::Ok) {
        return failure(error);
    }
    if (lexReadInt(params, "cost", current->cost, false, 0, MAX_AMOUNT,
                   cost, error) != Status::Ok) {
        return failure(error);
    }
    const Entity updated = buildEntity(id, revenue, cost);
    journal.recordUpdate(*current, updated);
    registry.replace(updated);
    return success(renderEntity("OK UPDATE", updated));
}

Outcome engine::opsRemove(Registry &registry, JournalLog &journal,
                          const map<string, string> &params) {
    string error;
    if (lexEnsureKeys(params, {"id"}, error) != Status::Ok) {
        return failure(error);
    }
    const string id = resolveId(params, error);
    if (!error.empty()) {
        return failure(error);
    }
    const Entity *entity = registry.find(id);
    if (entity == nullptr) {
        return failure(statusText(Status::NotFound));
    }
    journal.recordRemove(*entity);
    registry.remove(id);
    return success("OK REMOVE id=" + id);
}

Outcome engine::opsRollback(Registry &registry, JournalLog &journal,
                            const map<string, string> &params) {
    string error;
    if (lexEnsureKeys(params, {"steps"}, error) != Status::Ok) {
        return failure(error);
    }
    i64 steps = 1;
    if (lexReadInt(params, "steps", 1, false, 1, static_cast<i64>(MAX_ENTITIES),
                   steps, error) != Status::Ok) {
        return failure(error);
    }
    if (journal.rollback(registry, steps, error) != Status::Ok) {
        return failure(error);
    }
    return success("OK ROLLBACK steps=" + to_string(steps) +
                   " remaining=" + to_string(registry.count()));
}
