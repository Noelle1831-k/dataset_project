#include "common.hpp"
using namespace std;
using namespace engine;

OperationEngine::OperationEngine(Registry &registry, JournalLog &journal)
    : registry_(registry), journal_(journal) {}

Status OperationEngine::execute(const Request &request,
                                vector<string> &lines) {
    lines.clear();
    if (request.cmd == "REGISTER") {
        Record record;
        if (buildRecord(request.id, request.path, request.size,
                        request.category, record) != Status::Ok) {
            return Status::BadArg;
        }
        Status added = registry_.add(record);
        if (added != Status::Ok) return added;
        journal_.push("REGISTER", record.id, nullptr);
        lines.push_back("OK REGISTER id=" + to_string(record.id));
        return Status::Ok;
    }
    if (request.cmd == "UPDATE") {
        const Record *old = registry_.get(request.id);
        if (old == nullptr) return Status::NotFound;
        Record record;
        if (buildRecord(old->id, old->path, request.size,
                        request.category, record) != Status::Ok) {
            return Status::BadArg;
        }
        Record snapshot = *old;
        registry_.put(record);
        journal_.push("UPDATE", record.id, &snapshot);
        lines.push_back("OK UPDATE id=" + to_string(record.id));
        return Status::Ok;
    }
    if (request.cmd == "REMOVE") {
        const Record *old = registry_.get(request.id);
        if (old == nullptr) return Status::NotFound;
        Record snapshot = *old;
        registry_.discard(old->id);
        journal_.push("REMOVE", snapshot.id, &snapshot);
        lines.push_back("OK REMOVE id=" + to_string(snapshot.id));
        return Status::Ok;
    }
    if (request.cmd == "FILTER") {
        auto rows = filterRecords(registry_.records(), request.category,
                                  request.low, request.high);
        lines = renderFilter(rows);
        return Status::Ok;
    }
    if (request.cmd == "LEADERBOARD") {
        lines = renderLeaderboard(
            leaderboard(registry_.records(), request.limit));
        return Status::Ok;
    }
    if (request.cmd == "REPORT") {
        lines.push_back(reportLine(registry_.records()));
        return Status::Ok;
    }
    if (request.cmd == "ROLLBACK") {
        i64 actual = journal_.rollback(registry_, request.steps);
        lines.push_back("ROLLBACK count=" + to_string(actual));
        return Status::Ok;
    }
    return Status::Syntax;
}
