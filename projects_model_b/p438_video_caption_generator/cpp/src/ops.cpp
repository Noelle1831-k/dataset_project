#include "common.hpp"
using namespace std;
using namespace engine;

OperationEngine::OperationEngine(VideoRegistry& registry, JournalLog& journal)
    : registry_(registry), journal_(journal) {}

static OpResult fail(const string& code) {
    OpResult result;
    result.ok = false;
    result.error = code;
    return result;
}

static OpResult succeed(const string& line) {
    OpResult result;
    result.ok = true;
    result.line = line;
    return result;
}

OpResult OperationEngine::reg(const map<string, string>& pairs) {
    string problem = only_keys(pairs, {"vid", "dur_ms", "lang"});
    if (problem.empty()) problem = require_keys(pairs, {"vid", "dur_ms", "lang"});
    if (!problem.empty()) return fail(problem);
    if (!valid_tag(pairs.at("vid")) || !valid_tag(pairs.at("lang"), 12)) {
        return fail("ARG");
    }
    i64 dur_ms = 0;
    if (!parse_int(pairs.at("dur_ms"), 1, 3600000, dur_ms, problem)) {
        return fail(problem);
    }
    Video video = make_video(pairs.at("vid"), dur_ms, pairs.at("lang"));
    if (registry_.add(video) != Status::Ok) return fail("EXISTS");
    JournalEntry entry;
    entry.kind = JournalEntry::Kind::Reg;
    entry.vid = video.vid;
    journal_.record(entry);
    return succeed("OK REGISTER " + video.vid);
}

OpResult OperationEngine::caption(const map<string, string>& pairs) {
    string problem = only_keys(pairs, {"vid", "start_ms", "dur_ms", "text"});
    if (problem.empty()) {
        problem = require_keys(pairs, {"vid", "start_ms", "dur_ms", "text"});
    }
    if (!problem.empty()) return fail(problem);
    Video* video = registry_.get(pairs.at("vid"));
    if (video == nullptr) return fail("NOT_FOUND");
    i64 start_ms = 0;
    i64 dur_ms = 0;
    if (!parse_int(pairs.at("start_ms"), 0, 3600000, start_ms, problem)) {
        return fail(problem);
    }
    if (!parse_int(pairs.at("dur_ms"), 1, 3600000, dur_ms, problem)) {
        return fail(problem);
    }
    if (!valid_tag(pairs.at("text"), 40)) return fail("ARG");
    const Cue cue = make_cue(start_ms, dur_ms, pairs.at("text"));
    if (!fits(*video, cue)) return fail("RANGE");
    problem = install_cue(*video, cue);
    if (!problem.empty()) return fail(problem);
    JournalEntry entry;
    entry.kind = JournalEntry::Kind::Cap;
    entry.vid = video->vid;
    entry.cue = cue;
    journal_.record(entry);
    return succeed("OK CAPTION " + video->vid + " " + to_string(start_ms) + " " +
                   to_string(cue.end_ms()));
}

OpResult OperationEngine::revise(const map<string, string>& pairs) {
    string problem = only_keys(pairs, {"vid", "start_ms", "text"});
    if (problem.empty()) problem = require_keys(pairs, {"vid", "start_ms", "text"});
    if (!problem.empty()) return fail(problem);
    Video* video = registry_.get(pairs.at("vid"));
    if (video == nullptr) return fail("NOT_FOUND");
    i64 start_ms = 0;
    if (!parse_int(pairs.at("start_ms"), 0, 3600000, start_ms, problem)) {
        return fail(problem);
    }
    if (!valid_tag(pairs.at("text"), 40)) return fail("ARG");
    Cue* cue = video->cue_at(start_ms);
    if (cue == nullptr) return fail("NOT_FOUND");
    const string old_text = cue->text;
    cue->text = pairs.at("text");
    JournalEntry entry;
    entry.kind = JournalEntry::Kind::Rev;
    entry.vid = video->vid;
    entry.start_ms = start_ms;
    entry.old_text = old_text;
    journal_.record(entry);
    return succeed("OK REVISE " + video->vid + " " + to_string(start_ms));
}

OpResult OperationEngine::remove(const map<string, string>& pairs) {
    string problem = only_keys(pairs, {"vid", "start_ms"});
    if (problem.empty()) problem = require_keys(pairs, {"vid", "start_ms"});
    if (!problem.empty()) return fail(problem);
    Video* video = registry_.get(pairs.at("vid"));
    if (video == nullptr) return fail("NOT_FOUND");
    i64 start_ms = 0;
    if (!parse_int(pairs.at("start_ms"), 0, 3600000, start_ms, problem)) {
        return fail(problem);
    }
    Cue removed;
    if (!remove_cue(*video, start_ms, removed)) return fail("NOT_FOUND");
    JournalEntry entry;
    entry.kind = JournalEntry::Kind::Rem;
    entry.vid = video->vid;
    entry.cue = removed;
    journal_.record(entry);
    return succeed("OK REMOVE " + video->vid + " " + to_string(start_ms));
}

string OperationEngine::invert(const JournalEntry& entry) {
    if (entry.kind == JournalEntry::Kind::Reg) {
        registry_.remove(entry.vid);
        return "";
    }
    Video* video = registry_.get(entry.vid);
    if (video == nullptr) return "STATE";
    if (entry.kind == JournalEntry::Kind::Cap) {
        Cue removed;
        if (!remove_cue(*video, entry.cue.start_ms, removed)) return "STATE";
    } else if (entry.kind == JournalEntry::Kind::Rev) {
        Cue* cue = video->cue_at(entry.start_ms);
        if (cue == nullptr) return "STATE";
        cue->text = entry.old_text;
    } else if (entry.kind == JournalEntry::Kind::Rem) {
        if (!install_cue(*video, entry.cue).empty()) return "STATE";
    }
    return "";
}

OpResult OperationEngine::rollback(const map<string, string>& pairs) {
    string problem = only_keys(pairs, {"steps"});
    if (problem.empty()) problem = require_keys(pairs, {"steps"});
    if (!problem.empty()) return fail(problem);
    i64 steps = 0;
    if (!parse_int(pairs.at("steps"), 0, 1000000, steps, problem)) {
        return fail(problem);
    }
    i64 applied = 0;
    const bool ok = journal_.rollback(steps, [this](const JournalEntry& entry) {
        return invert(entry);
    }, applied, problem);
    if (!ok) return fail(problem);
    return succeed("OK ROLLBACK " + to_string(applied));
}

OpResult OperationEngine::report(const map<string, string>& pairs) {
    string problem = only_keys(pairs, {"vid"});
    if (problem.empty()) problem = require_keys(pairs, {"vid"});
    if (!problem.empty()) return fail(problem);
    const Video* video = registry_.get(pairs.at("vid"));
    if (video == nullptr) return fail("NOT_FOUND");
    OpResult result;
    result.ok = true;
    result.data = video;
    return result;
}
