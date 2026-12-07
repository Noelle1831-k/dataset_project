#include "common.hpp"

using namespace std;
using namespace engine;

Status OperationEngine::registerModule(const Module &module, string &line) {
    if (registry_.count() >= MODULE_CAPACITY) {
        return Status::Full;
    }
    if (registry_.has(module.id)) {
        return Status::Exists;
    }
    journal_.record(module.id, registry_.snapshot(module.id));
    registry_.add(module);
    line = "OK REGISTER id=" + module.id + " total=" + to_string(module.total()) +
           " status=" + sizeName(module.size()) +
           " density=" + to_string(module.density());
    return Status::Ok;
}

Status OperationEngine::updateModule(const string &id, const string &field,
                                     i64 value, string &line) {
    const Module *current = registry_.find(id);
    if (current == nullptr) {
        return Status::NotFound;
    }
    if (field != "loc" && field != "comments" &&
        field != "blanks" && field != "deps") {
        return Status::BadArg;
    }
    const Snapshot before = registry_.snapshot(id);
    journal_.record(id, before);
    Module updated = before.value;
    if (field == "loc") {
        updated.loc = value;
    } else if (field == "comments") {
        updated.comments = value;
    } else if (field == "blanks") {
        updated.blanks = value;
    } else if (field == "deps") {
        updated.deps = value;
    } else {
        return Status::BadArg;
    }
    registry_.put(updated);
    line = "OK UPDATE id=" + id + " field=" + field + " value=" + to_string(value) +
           " status=" + sizeName(updated.size());
    return Status::Ok;
}

Status OperationEngine::removeModule(const string &id, string &line) {
    const Module *current = registry_.find(id);
    if (current == nullptr) {
        return Status::NotFound;
    }
    journal_.record(id, registry_.snapshot(id));
    registry_.remove(id);
    line = "OK REMOVE id=" + id + " remaining=" + to_string(registry_.count());
    return Status::Ok;
}

Status OperationEngine::rollback(size_t steps, string &line) {
    if (journal_.depth() == 0) {
        return Status::Empty;
    }
    const size_t applied = journal_.rollback(registry_, steps);
    line = "OK ROLLBACK applied=" + to_string(applied) +
           " journal=" + to_string(journal_.depth());
    return Status::Ok;
}

const Registry &OperationEngine::registry() const {
    return registry_;
}

const JournalLog &OperationEngine::journal() const {
    return journal_;
}
