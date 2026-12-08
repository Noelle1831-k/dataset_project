#include "common.hpp"

#include <algorithm>

using namespace std;
using namespace engine;

namespace engine {

static const Lines kFilterKeys = {"project", "module", "severity", "status"};

Filters parse_filters(const Args &args, bool allow_empty) {
    require_keys(args, kFilterKeys);
    Filters filters;
    if (args.count("project") != 0) filters["project"] = decode_name(args.at("project"), 20);
    if (args.count("module") != 0) filters["module"] = decode_name(args.at("module"), 20);
    if (args.count("severity") != 0) {
        const string value = decode_name(args.at("severity"));
        if (!valid_severity(value)) throw ProtocolError(Status::BadArg, "ARG");
        filters["severity"] = value;
    }
    if (args.count("status") != 0) {
        const string value = decode_name(args.at("status"));
        if (!valid_status(value)) throw ProtocolError(Status::BadArg, "ARG");
        filters["status"] = value;
    }
    if (filters.empty() && !allow_empty) throw ProtocolError(Status::BadArg, "ARG");
    return filters;
}

bool filter_matches(const Record &record, const Filters &filters) {
    auto project = filters.find("project");
    if (project != filters.end() && record.project != project->second) return false;
    auto module = filters.find("module");
    if (module != filters.end() && record.module != module->second) return false;
    auto severity = filters.find("severity");
    if (severity != filters.end() && record.severity != severity->second) return false;
    auto status = filters.find("status");
    if (status != filters.end() && record.status != status->second) return false;
    return true;
}

static bool ranked_before(const Record &left, const Record &right, i64 tick) {
    const i64 left_score = risk_score(left, tick);
    const i64 right_score = risk_score(right, tick);
    if (left_score != right_score) return left_score > right_score;
    if (left.occurrences != right.occurrences) return left.occurrences > right.occurrences;
    return left.id < right.id;
}

Lines filter_records(const Registry &registry, const Args &args) {
    const Filters filters = parse_filters(args, false);
    vector<Record> chosen;
    for (const Record &record : registry.all()) {
        if (filter_matches(record, filters)) chosen.push_back(record);
    }
    const i64 tick = registry.tick();
    sort(chosen.begin(), chosen.end(), [tick](const Record &left, const Record &right) {
        return ranked_before(left, right, tick);
    });
    Lines lines = {"MATCH n=" + to_string(chosen.size())};
    for (const Record &record : chosen) {
        lines.push_back("ROW id=" + record.id + " project=" + record.project +
                        " module=" + record.module + " severity=" + record.severity +
                        " status=" + record.status + " occurrences=" + to_string(record.occurrences) +
                        " score=" + to_string(risk_score(record, tick)));
    }
    return lines;
}

Lines leaderboard(const Registry &registry, const Args &args) {
    require_keys(args, {"project", "module", "severity", "status", "k"}, {"k"});
    const i64 top_k = decode_int(args.at("k"), 1, 100);
    Args filter_args;
    for (const string &key : kFilterKeys) {
        auto found = args.find(key);
        if (found != args.end()) filter_args[key] = found->second;
    }
    const Filters filters = parse_filters(filter_args, true);
    vector<Record> chosen;
    for (const Record &record : registry.all()) {
        if (filter_matches(record, filters)) chosen.push_back(record);
    }
    const i64 tick = registry.tick();
    sort(chosen.begin(), chosen.end(), [tick](const Record &left, const Record &right) {
        return ranked_before(left, right, tick);
    });
    Lines lines = {"COUNT n=" + to_string(chosen.size())};
    const size_t limit = static_cast<size_t>(top_k) < chosen.size()
        ? static_cast<size_t>(top_k) : chosen.size();
    for (size_t index = 0; index < limit; ++index) {
        lines.push_back("RANK rank=" + to_string(index + 1) + " id=" + chosen[index].id +
                        " severity=" + chosen[index].severity +
                        " score=" + to_string(risk_score(chosen[index], tick)));
    }
    return lines;
}

}  // namespace engine
