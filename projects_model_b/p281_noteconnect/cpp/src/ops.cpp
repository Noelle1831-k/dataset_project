#include "common.hpp"

using namespace std;
using namespace engine;

Outcome engine::success(vector<string> lines) {
    Outcome result;
    result.lines = std::move(lines);
    return result;
}

Outcome engine::failure(Status status) {
    Outcome result;
    result.status = status;
    return result;
}

OperationEngine::OperationEngine(Registry& registry_ref, Journal& journal_ref)
    : registry(registry_ref), journal(journal_ref) {}

Outcome OperationEngine::add(const string& id, const string& title,
                             const string& tag, i64 score) {
    if (registry.has(id)) {
        return failure(Status::Exists);
    }
    if (validate_score(score) != Status::Ok) {
        return failure(Status::BadArg);
    }
    journal.record(registry);
    registry.add(make_note(id, title, tag, score));
    vector<string> lines{"OK ADD " + id};
    if (should_alert(score)) {
        lines.push_back("ALERT " + id + " HIGH");
    }
    return success(lines);
}

Outcome OperationEngine::link(const string& source, const string& target) {
    if (source == target) {
        return failure(Status::BadArg);
    }
    if (!registry.has(source) || !registry.has(target)) {
        return failure(Status::NotFound);
    }
    if (registry.get(source)->links.count(target) != 0) {
        return failure(Status::Exists);
    }
    journal.record(registry);
    Status status = link_notes(registry.notes(), source, target);
    if (status != Status::Ok) {
        return failure(status);
    }
    return success({"OK LINK " + source + " " + target});
}

Outcome OperationEngine::update(const string& id, const string& tag, i64 score) {
    Note* note = registry.get(id);
    if (note == nullptr) {
        return failure(Status::NotFound);
    }
    journal.record(registry);
    note->tag = tag;
    note->score = score;
    vector<string> lines{"OK UPDATE " + id};
    if (should_alert(score)) {
        lines.push_back("ALERT " + id + " HIGH");
    }
    return success(lines);
}

Outcome OperationEngine::remove(const string& id) {
    if (!registry.has(id)) {
        return failure(Status::NotFound);
    }
    journal.record(registry);
    unlink_all(registry.notes(), id);
    registry.remove(id);
    return success({"OK REMOVE " + id + " notes=" + to_string(registry.count())});
}

Outcome OperationEngine::rollback(size_t steps) {
    Status status = journal.rollback(steps, registry);
    if (status != Status::Ok) {
        return failure(status);
    }
    return success({"OK ROLLBACK " + to_string(steps) +
                    " notes=" + to_string(registry.count())});
}
