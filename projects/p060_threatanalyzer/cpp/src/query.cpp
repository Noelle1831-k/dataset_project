#include "app.hpp"

#include <algorithm>

namespace Query {

bool matches(const Threat &record, int status_code, int minimum_severity) {
    if (status_code >= 0 && record.status != status_code) {
        return false;
    }
    return record.severity >= minimum_severity;
}

std::vector<std::string> list_threats(Store &store,
                                      const std::vector<std::string> &args) {
    if (!Parser::exact_args(args, 2)) {
        return {"ERR ARGS"};
    }
    int status_code = -1;
    if (args[0] != "ALL") {
        status_code = Parser::parse_status(args[0]);
        if (status_code < 0) {
            return {"ERR STATUS"};
        }
    }
    int minimum_severity = 0;
    if (!Parser::parse_int(args[1], minimum_severity, 1, 5)) {
        return {"ERR SEV_RANGE"};
    }
    std::vector<Threat *> selected;
    for (Threat &record : store.items) {
        if (matches(record, status_code, minimum_severity)) {
            selected.push_back(&record);
        }
    }
    std::sort(selected.begin(), selected.end(),
              [](const Threat *left, const Threat *right) {
                  return left->id < right->id;
              });
    std::vector<std::string> lines;
    lines.push_back("LIST " + std::to_string(selected.size()));
    for (const Threat *record : selected) {
        lines.push_back(record->id + " " + std::to_string(record->severity) + " " +
                        std::to_string(record->confidence) + " " +
                        Parser::status_name(record->status) + " " + record->source);
    }
    return lines;
}

std::vector<Threat *> scan_for_status(Store &store, int wanted) {
    std::vector<Threat *> found;
    for (Threat &record : store.items) {
        if (record.status == wanted) {
            found.push_back(&record);
        }
    }
    return found;
}

Threat *first_above(Store &store, int threshold) {
    for (Threat &record : store.items) {
        if (record.confidence > threshold) {
            return &record;
        }
    }
    return nullptr;
}

}
