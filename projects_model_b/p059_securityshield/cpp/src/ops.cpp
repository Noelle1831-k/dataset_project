#include "common.hpp"

using namespace std;
using namespace engine;

vector<string> OperationEngine::registerDevice(const vector<string>& tokens) {
    if (tokens.size() != 4) throw CommandError("SYNTAX");
    const string id = validateId(tokens[1]);
    const string kind = validateKind(tokens[2]);
    const i64 score = validateScore(tokens[3]);
    if (registry_.contains(id)) throw CommandError("EXISTS");
    journal_.record("register", id, nullptr);
    registry_.put(buildDevice(id, kind, score));
    return {"OK REGISTER id=" + id + " kind=" + kind + " score=" +
            to_string(score) + " status=active"};
}

vector<string> OperationEngine::updateDevice(const vector<string>& tokens) {
    if (tokens.size() != 4) throw CommandError("SYNTAX");
    const string id = validateId(tokens[1]);
    const i64 score = validateScore(tokens[2]);
    const string status = validateStatus(tokens[3]);
    Device* device = registry_.findMutable(id);
    if (device == nullptr) throw CommandError("NOT_FOUND");
    const Device previous = device->snapshot();
    journal_.record("update", id, &previous);
    device->score = score;
    device->status = status;
    registry_.put(*device);
    return {"OK UPDATE id=" + id + " score=" + to_string(score) +
            " status=" + status};
}

vector<string> OperationEngine::removeDevice(const vector<string>& tokens) {
    if (tokens.size() != 2) throw CommandError("SYNTAX");
    const string id = validateId(tokens[1]);
    const Device* device = registry_.find(id);
    if (device == nullptr) throw CommandError("NOT_FOUND");
    journal_.record("remove", id, device);
    registry_.erase(id);
    return {"OK REMOVE id=" + id + " remaining=" + to_string(registry_.size())};
}

vector<string> OperationEngine::scanDevice(const vector<string>& tokens) {
    if (tokens.size() != 3) throw CommandError("SYNTAX");
    const string id = validateId(tokens[1]);
    const i64 severity = decodeInteger(tokens[2], 1, 5, "BAD_SEVERITY");
    Device* device = registry_.findMutable(id);
    if (device == nullptr) throw CommandError("NOT_FOUND");
    const Device previous = device->snapshot();
    journal_.record("scan", id, &previous);
    device->risk += severity * 10;
    device->scans += 1;
    bool quarantined = false;
    if (device->status == "active" && device->risk >= QUARANTINE_RISK) {
        device->status = "quarantined";
        quarantined = true;
    }
    registry_.put(*device);
    const int alert = severity >= 4 || quarantined ? 1 : 0;
    return {"OK SCAN id=" + id + " severity=" + to_string(severity) +
            " risk=" + to_string(device->risk) + " status=" + device->status +
            " alert=" + to_string(alert)};
}

vector<string> OperationEngine::rollback(const vector<string>& tokens) {
    if (tokens.size() != 2) throw CommandError("SYNTAX");
    const i64 steps = decodeInteger(tokens[1], 1, 1000, "BAD_ARG");
    if (steps > static_cast<i64>(journal_.size())) throw CommandError("EMPTY");
    for (i64 index = 0; index < steps; ++index) {
        optional<JournalEntry> entry = journal_.pop();
        if (!entry.has_value()) throw CommandError("EMPTY");
        if (entry->op == "register") {
            registry_.erase(entry->id);
        } else if (entry->previous.has_value()) {
            registry_.restore(*entry->previous);
        }
    }
    return {"OK ROLLBACK steps=" + to_string(steps) + " remaining=" +
            to_string(journal_.size()) + " devices=" + to_string(registry_.size())};
}
