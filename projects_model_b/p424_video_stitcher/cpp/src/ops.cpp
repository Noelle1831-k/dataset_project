#include "common.hpp"
using namespace std;
namespace engine {

static const vector<string> FIELDS = {"duration", "fps", "width", "height", "bitrate", "quality"};

string ops_register(Registry& registry, Journal& journal, const Args& args) {
    vector<string> allowed = FIELDS;
    allowed.push_back("id");
    if (!lex_only(args, allowed) || !args.has("id")) return "ERR SYNTAX";
    for (const string& field : FIELDS) if (!args.has(field)) return "ERR SYNTAX";
    if (!lex_is_id(args.get("id"))) return "ERR ARG";
    unordered_map<string, i64> values;
    for (const string& field : FIELDS) {
        i64 value = 0;
        if (!lex_bounded(args.get(field), -1000000000000LL, 1000000000000LL, value)
            || !dom_valid_field(field, value)) return "ERR ARG";
        values[field] = value;
    }
    if (reg_find_clip(registry, args.get("id"))) return "ERR EXISTS";
    jrn_capture(journal, registry);
    Clip clip;
    clip.id = args.get("id");
    clip.duration = values["duration"];
    clip.fps = static_cast<int>(values["fps"]);
    clip.width = static_cast<int>(values["width"]);
    clip.height = static_cast<int>(values["height"]);
    clip.bitrate = static_cast<int>(values["bitrate"]);
    clip.quality = static_cast<int>(values["quality"]);
    reg_add_clip(registry, clip);
    return "OK REGISTER id=" + clip.id + " clips=" + to_string(registry.clips.size());
}

string ops_update(Registry& registry, Journal& journal, const Args& args) {
    vector<string> allowed = FIELDS;
    allowed.push_back("id");
    if (!lex_only(args, allowed) || !args.has("id")) return "ERR SYNTAX";
    if (!lex_is_id(args.get("id"))) return "ERR ARG";
    Clip* clip = reg_find_clip(registry, args.get("id"));
    if (!clip) return "ERR NOT_FOUND";
    vector<string> supplied;
    for (const string& field : FIELDS) if (args.has(field)) supplied.push_back(field);
    if (supplied.empty()) return "ERR SYNTAX";
    unordered_map<string, i64> values;
    for (const string& field : supplied) {
        i64 value = 0;
        if (!lex_bounded(args.get(field), -1000000000000LL, 1000000000000LL, value)
            || !dom_valid_field(field, value)) return "ERR ARG";
        values[field] = value;
    }
    vector<string> affected = reg_projects_using(registry, args.get("id"));
    jrn_capture(journal, registry);
    Clip next = *clip;
    for (const auto& entry : values) {
        if (entry.first == "duration") next.duration = entry.second;
        if (entry.first == "fps") next.fps = static_cast<int>(entry.second);
        if (entry.first == "width") next.width = static_cast<int>(entry.second);
        if (entry.first == "height") next.height = static_cast<int>(entry.second);
        if (entry.first == "bitrate") next.bitrate = static_cast<int>(entry.second);
        if (entry.first == "quality") next.quality = static_cast<int>(entry.second);
    }
    reg_add_clip(registry, next);
    reg_rebuild(registry, affected);
    return "OK UPDATE id=" + next.id + " projects=" + to_string(affected.size());
}

string ops_remove(Registry& registry, Journal& journal, const Args& args) {
    if (!lex_only(args, {"id"}) || !args.has("id")) return "ERR SYNTAX";
    if (!lex_is_id(args.get("id"))) return "ERR ARG";
    if (!reg_find_clip(registry, args.get("id"))) return "ERR NOT_FOUND";
    if (!reg_projects_using(registry, args.get("id")).empty()) return "ERR IN_USE";
    jrn_capture(journal, registry);
    string cid = args.get("id");
    reg_remove_clip(registry, cid);
    return "OK REMOVE id=" + cid + " clips=" + to_string(registry.clips.size());
}

string ops_stitch(Registry& registry, Journal& journal, const Args& args) {
    vector<string> allowed = {"project", "clips", "mode", "overlap"};
    if (!lex_only(args, allowed)) return "ERR SYNTAX";
    for (const string& key : allowed) if (!args.has(key)) return "ERR SYNTAX";
    string mode = args.get("mode");
    if (!lex_is_id(args.get("project")) || (mode != "cut" && mode != "fade" && mode != "wipe"))
        return "ERR ARG";
    i64 overlap = 0;
    if (!lex_bounded(args.get("overlap"), 0, 2000, overlap) || (mode == "cut" && overlap != 0))
        return "ERR ARG";
    vector<string> ids = lex_csv(args.get("clips"));
    if (ids.size() < 2) return "ERR ARG";
    for (const string& cid : ids) if (!reg_find_clip(registry, cid)) return "ERR NOT_FOUND";
    jrn_capture(journal, registry);
    Project project = dom_assemble(args.get("project"), ids, mode, overlap, registry.clips);
    reg_add_project(registry, project);
    return "OK STITCH project=" + project.id + " clips=" + to_string(ids.size()) +
        " total=" + to_string(project.total) + " smooth=" + to_string(project.smooth) +
        " mode=" + mode + " clamped=" + to_string(project.clamped) + " alerts=" + project.alerts;
}

string ops_inspect(Registry& registry, Journal& journal, const Args& args) {
    if (args.data.empty()) {
        return "HISTORY mutations=" + to_string(journal.snapshots.size()) +
            " clips=" + to_string(registry.clips.size()) +
            " projects=" + to_string(registry.projects.size());
    }
    if (!lex_only(args, {"clip", "project"})) return "ERR SYNTAX";
    if (args.has("clip") && args.has("project")) return "ERR SYNTAX";
    if (args.has("clip")) {
        Clip* clip = reg_find_clip(registry, args.get("clip"));
        return clip ? met_render_clip(*clip) : "ERR NOT_FOUND";
    }
    Project* project = reg_find_project(registry, args.get("project"));
    return project ? met_render_project(*project) : "ERR NOT_FOUND";
}
}
