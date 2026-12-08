#include "common.hpp"

using namespace std;
using namespace engine;

OperationEngine::OperationEngine(Registry& registry, JournalLog& journal)
    : registry_(registry), journal_(journal) {}

void OperationEngine::prepare() {
    journal_.capture(registry_);
}

string OperationEngine::add(const vector<string>& args) {
    if (args.size() != 5) {
        return status_code(Status::Syntax);
    }
    const string& ident = args[0];
    if (!valid_identifier(ident)) {
        return status_code(Status::BadValue);
    }
    string brush;
    if (!decode_choice(args[1], brushes(), brush)) {
        return status_code(Status::BadValue);
    }
    i64 size = 0;
    Status status = decode_bounded(args[2], 1, 512, size);
    if (status != Status::Ok) {
        return status_code(status);
    }
    i64 opacity = 0;
    status = decode_bounded(args[3], 0, 10000, opacity);
    if (status != Status::Ok) {
        return status_code(status);
    }
    string blend;
    if (!decode_choice(args[4], blends(), blend)) {
        return status_code(Status::BadValue);
    }
    if (registry_.contains(ident)) {
        return status_code(Status::Duplicate);
    }
    Stroke stroke;
    status = build_stroke(ident, brush, size, opacity, blend, 0, stroke);
    if (status != Status::Ok) {
        return status_code(status);
    }
    prepare();
    registry_.add(stroke);
    return "OK ADD id=" + ident + " total=" + to_string(registry_.count());
}

string OperationEngine::update(const vector<string>& args) {
    if (args.size() < 2 || args.size() > 4) {
        return status_code(Status::Syntax);
    }
    const string& ident = args[0];
    Stroke* current = registry_.find(ident);
    if (current == nullptr) {
        return status_code(Status::NotFound);
    }
    bool hasSize = false;
    bool hasOpacity = false;
    bool hasBlend = false;
    i64 size = current->size;
    i64 opacity = current->opacity;
    string blend = current->blend;
    int changed = 0;
    for (size_t index = 1; index < args.size(); ++index) {
        string key;
        string raw;
        if (!split_key_value(args[index], key, raw)) {
            return status_code(Status::Syntax);
        }
        if (key != "size" && key != "opacity" && key != "blend") {
            return status_code(Status::BadKey);
        }
        bool* seen = nullptr;
        if (key == "size") {
            seen = &hasSize;
        } else if (key == "opacity") {
            seen = &hasOpacity;
        } else {
            seen = &hasBlend;
        }
        if (*seen) {
            return status_code(Status::BadKey);
        }
        if (key == "blend") {
            if (!decode_choice(raw, blends(), blend)) {
                return status_code(Status::BadValue);
            }
        } else {
            i64 low = key == "size" ? 1 : 0;
            i64 high = key == "size" ? 512 : 10000;
            i64 parsed = 0;
            Status status = decode_bounded(raw, low, high, parsed);
            if (status != Status::Ok) {
                return status_code(status);
            }
            if (key == "size") {
                size = parsed;
            } else {
                opacity = parsed;
            }
        }
        *seen = true;
        ++changed;
    }
    prepare();
    current->size = size;
    current->opacity = opacity;
    current->blend = blend;
    return "OK UPDATE id=" + ident + " changed=" + to_string(changed);
}

string OperationEngine::remove(const vector<string>& args) {
    if (args.size() != 1) {
        return status_code(Status::Syntax);
    }
    const string& ident = args[0];
    if (!registry_.contains(ident)) {
        return status_code(Status::NotFound);
    }
    prepare();
    registry_.remove(ident);
    return "OK REMOVE id=" + ident + " total=" + to_string(registry_.count());
}

string OperationEngine::rollback(const vector<string>& args) {
    if (args.size() != 1) {
        return status_code(Status::Syntax);
    }
    i64 steps = 0;
    if (!decode_i64(args[0], steps) || steps < 0 || steps > 100000) {
        return status_code(Status::BadValue);
    }
    i64 effective = journal_.rollback(registry_, steps);
    return "OK ROLLBACK steps=" + to_string(effective)
        + " total=" + to_string(registry_.count());
}

Alerts OperationEngine::alert_counts() const {
    Alerts alerts;
    for (const Stroke& row : registry_.values()) {
        if (is_low(row.opacity)) {
            alerts.low += 1;
        }
        if (is_high(row.opacity)) {
            alerts.high += 1;
        }
        if (is_oversize(row.size)) {
            alerts.oversize += 1;
        }
    }
    return alerts;
}

Registry& OperationEngine::registry() {
    return registry_;
}
