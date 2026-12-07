#include "common.hpp"

using namespace std;
using namespace engine;

namespace {

const vector<string> FILTER_KEYS =
    {"fmt", "status", "src", "dst", "mincues", "maxcues", "by", "k"};
const vector<string> SORT_FIELDS = {"id", "cues", "chars", "cost", "coverage"};

i64 value_of(const Project& project, const string& field) {
    if (field == "cues") return project.cues;
    if (field == "chars") return project.chars;
    if (field == "cost") return project.cost;
    if (field == "coverage") return project.coverage;
    return 0;
}

bool matches(const Project& project, const Fields& active) {
    if (active.has("fmt") && project.fmt != active.at("fmt")) return false;
    if (active.has("status") && project.status != active.at("status")) return false;
    if (active.has("src") && project.src != active.at("src")) return false;
    if (active.has("dst") && project.dst != active.at("dst")) return false;
    if (active.has("mincues") && project.cues < stoll(active.at("mincues"))) {
        return false;
    }
    if (active.has("maxcues") && project.cues > stoll(active.at("maxcues"))) {
        return false;
    }
    return true;
}

bool compare_rows(Project* left, Project* right, const string& by) {
    if (by == "id") return left->pid < right->pid;
    i64 a = value_of(*left, by);
    i64 b = value_of(*right, by);
    if (a != b) return a > b;
    return left->pid < right->pid;
}

}  // namespace

vector<string> engine::filter_projects(Registry& registry,
                                       const Fields& fields) {
    has_only(fields, FILTER_KEYS);
    Fields active;
    if (fields.has("fmt")) active.data["fmt"] = parse_enum(fields.at("fmt"), FORMATS);
    if (fields.has("status")) {
        active.data["status"] = parse_enum(fields.at("status"), STATUSES);
    }
    if (fields.has("src")) active.data["src"] = parse_enum(fields.at("src"), LANGS);
    if (fields.has("dst")) active.data["dst"] = parse_enum(fields.at("dst"), LANGS);
    string by = fields.has("by") ? parse_enum(fields.at("by"), SORT_FIELDS) : "id";
    i64 limit = fields.has("k") ? parse_int(fields.at("k"), 1, 1000) : -1;
    i64 low = fields.has("mincues")
        ? parse_int(fields.at("mincues"), 0, MAX_CUES) : -1;
    i64 high = fields.has("maxcues")
        ? parse_int(fields.at("maxcues"), 0, MAX_CUES) : -1;
    if (low >= 0 && high >= 0 && low > high) throw CommandError{Status::Range};
    if (low >= 0) active.data["mincues"] = to_string(low);
    if (high >= 0) active.data["maxcues"] = to_string(high);
    vector<Project*> matched;
    for (Project* project : registry.all_sorted()) {
        if (matches(*project, active)) matched.push_back(project);
    }
    sort(matched.begin(), matched.end(),
         [&by](Project* a, Project* b) { return compare_rows(a, b, by); });
    if (limit > 0 && static_cast<i64>(matched.size()) > limit) {
        matched.resize(static_cast<size_t>(limit));
    }
    vector<string> lines;
    for (Project* project : matched) lines.push_back(render_row(*project));
    lines.push_back("COUNT n=" + to_string(static_cast<i64>(matched.size())));
    return lines;
}

vector<string> engine::leaderboard(Registry& registry, const Fields& fields) {
    has_only(fields, {"k", "by"});
    string by = parse_enum(fields.at("by"), SORT_FIELDS);
    if (by == "id") throw CommandError{Status::Arg};
    i64 limit = parse_int(fields.at("k"), 1, 500);
    vector<Project*> rows = registry.all_sorted();
    sort(rows.begin(), rows.end(),
         [&by](Project* a, Project* b) { return compare_rows(a, b, by); });
    vector<string> lines;
    i64 pos = 0;
    for (Project* project : rows) {
        if (pos >= limit) break;
        pos += 1;
        lines.push_back("RANK n=" + to_string(pos) + " id=" + project->pid +
                        " value=" + to_string(value_of(*project, by)));
    }
    if (lines.empty()) lines.push_back("RANK none=1");
    return lines;
}
