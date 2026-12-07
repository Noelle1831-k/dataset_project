#include "common.hpp"

using namespace std;
using namespace engine;

namespace {

const vector<string> CREATE_KEYS =
    {"id", "video", "src", "dst", "fmt", "cues", "chars"};

}  // namespace

vector<string> OperationEngine::create(const Fields& fields) {
    has_only(fields, CREATE_KEYS);
    require_fields(fields, CREATE_KEYS);
    string pid = parse_word(fields.at("id"));
    string video = parse_word(fields.at("video"), 1, 32);
    string src = parse_enum(fields.at("src"), LANGS);
    string dst = parse_enum(fields.at("dst"), LANGS);
    string fmt = parse_enum(fields.at("fmt"), FORMATS);
    if (src == dst) throw CommandError{Status::Arg};
    i64 cues = parse_int(fields.at("cues"), 1, MAX_CUES);
    i64 chars = parse_int(fields.at("chars"), 0, MAX_CHARS);
    Project project = build_project(pid, video, src, dst, fmt, cues, chars);
    if (!reg.add(project)) throw CommandError{Status::Dup};
    jrn.record_create(pid);
    vector<string> out;
    out.push_back("OK id=" + pid + " cost=" + to_string(project.cost) +
                  " status=" + OPEN);
    return out;
}

vector<string> OperationEngine::translate(const Fields& fields) {
    has_only(fields, {"id", "segs"});
    require_fields(fields, {"id", "segs"});
    string pid = parse_word(fields.at("id"));
    Project* project = reg.get(pid);
    if (project == nullptr) throw CommandError{Status::NotFound};
    if (project->status == LOCKED) throw CommandError{Status::State};
    i64 segs = parse_int(fields.at("segs"), 0, project->cues);
    Snapshot snap = snapshot_of(*project);
    project->segs = segs;
    project->coverage = coverage_bps(segs, project->cues);
    project->status = classify(segs, project->cues);
    jrn.record_mutation(pid, snap);
    string line = "OK id=" + pid + " status=" + project->status +
                  " coverage=" + to_string(project->coverage) +
                  " segs=" + to_string(segs);
    if (project->coverage < LOW_COVERAGE) line += " alert=LOW";
    return {line};
}

vector<string> OperationEngine::revise(const Fields& fields) {
    has_only(fields, {"id", "cues", "chars", "fmt"});
    require_fields(fields, {"id", "cues", "chars"});
    string pid = parse_word(fields.at("id"));
    Project* project = reg.get(pid);
    if (project == nullptr) throw CommandError{Status::NotFound};
    if (project->status == LOCKED) throw CommandError{Status::State};
    i64 cues = parse_int(fields.at("cues"), 1, MAX_CUES);
    i64 chars = parse_int(fields.at("chars"), 0, MAX_CHARS);
    string fmt = fields.has("fmt")
        ? parse_enum(fields.at("fmt"), FORMATS) : project->fmt;
    if (cues > MAX_CUES || chars > MAX_CHARS) {
        throw CommandError{Status::Range};
    }
    Snapshot snap = snapshot_of(*project);
    project->cues = cues;
    project->chars = chars;
    project->fmt = fmt;
    project->segs = 0;
    project->coverage = 0;
    project->status = OPEN;
    project->rev += 1;
    refresh_cost(*project);
    jrn.record_mutation(pid, snap);
    return {"OK id=" + pid + " cost=" + to_string(project->cost) +
            " rev=" + to_string(project->rev) + " status=" + project->status};
}

vector<string> OperationEngine::lock(const Fields& fields) {
    has_only(fields, {"id"});
    require_fields(fields, {"id"});
    string pid = parse_word(fields.at("id"));
    Project* project = reg.get(pid);
    if (project == nullptr) throw CommandError{Status::NotFound};
    if (project->status != LOCKED) {
        Snapshot snap = snapshot_of(*project);
        project->status = LOCKED;
        jrn.record_mutation(pid, snap);
    }
    return {"OK id=" + pid + " status=" + project->status};
}

vector<string> OperationEngine::rollback(const Fields& fields) {
    has_only(fields, {"n"});
    require_fields(fields, {"n"});
    i64 n = parse_int(fields.at("n"), 1, 1000);
    if (n > jrn.size()) throw CommandError{Status::Range};
    jrn.undo(reg, n);
    return {"OK rolled=" + to_string(n) + " size=" + to_string(jrn.size())};
}
