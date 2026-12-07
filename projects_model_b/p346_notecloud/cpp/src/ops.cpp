#include "common.hpp"

using namespace std;
using namespace engine;

namespace {

const vector<string> kRegKeys = {"name", "visibility"};
const vector<string> kAddKeys = {"nb", "title", "tags", "words", "pinned"};
const vector<string> kUpdKeys = {"note", "title", "tags", "words", "pinned"};
const vector<string> kRmKeys = {"note"};
const vector<string> kRbKeys = {"steps"};

void need(const Params& params, const vector<string>& keys) {
    for (const string& key : keys) {
        if (params.find(key) == params.end()) {
            throw ProtocolError("ARGS");
        }
    }
}

}  // namespace

OperationEngine::OperationEngine(Registry& registry, Journal& log)
    : reg(registry), journal(log) {}

vector<string> OperationEngine::run_register(const Params& params) {
    reject_unknown(params, kRegKeys);
    need(params, kRegKeys);
    string name = check_name(params.at("name"));
    string visibility = check_visibility(params.at("visibility"));
    if (reg.name_taken(name)) {
        throw ProtocolError("DUP_NAME");
    }
    Notebook* nb = reg.add_notebook(name, visibility);
    reg.touch();
    JournalEntry entry;
    entry.kind = "add_nb";
    entry.nb = nb->id;
    entry.seq = reg.rev;
    journal.record(entry);
    return {"OK NB " + to_string(nb->id) + " " + nb->name + " " + nb->visibility};
}

vector<string> OperationEngine::run_add(const Params& params) {
    reject_unknown(params, kAddKeys);
    need(params, {"nb", "title", "words"});
    i64 nb_id = decode_int(params.at("nb"));
    i64 words = decode_int(params.at("words"));
    i64 pinned = int_param(params, "pinned", kAddKeys, false, 0);
    if (reg.notebook(nb_id) == nullptr) {
        throw ProtocolError("NO_NB");
    }
    string title = check_title(params.at("title"));
    auto it = params.find("tags");
    vector<string> tags = parse_tags(it == params.end() ? "-" : it->second);
    check_words(words);
    check_pinned(pinned);
    Note* note = reg.add_note(nb_id, title, tags, words, pinned);
    reg.touch();
    JournalEntry entry;
    entry.kind = "add_note";
    entry.note = note->id;
    entry.seq = reg.rev;
    journal.record(entry);
    return {"OK NOTE " + to_string(note->id) + " nb=" + to_string(note->nb) +
            " title=" + note->title + " tags=" + canonical_tags(note->tags) +
            " words=" + to_string(note->words) + " pinned=" +
            to_string(note->pinned) + " rev=" + to_string(note->rev)};
}

vector<string> OperationEngine::run_update(const Params& params) {
    reject_unknown(params, kUpdKeys);
    need(params, {"note"});
    bool has_title = params.find("title") != params.end();
    bool has_tags = params.find("tags") != params.end();
    bool has_words = params.find("words") != params.end();
    bool has_pinned = params.find("pinned") != params.end();
    if (!has_title && !has_tags && !has_words && !has_pinned) {
        throw ProtocolError("ARGS");
    }
    i64 note_id = decode_int(params.at("note"));
    i64 words = has_words ? decode_int(params.at("words")) : 0;
    i64 pinned = has_pinned ? int_param(params, "pinned", kUpdKeys, false, 0) : 0;
    Note* note = reg.note(note_id);
    if (note == nullptr) {
        throw ProtocolError("NO_NOTE");
    }
    string title = has_title ? check_title(params.at("title")) : "";
    vector<string> tags = has_tags ? parse_tags(params.at("tags")) : vector<string>();
    if (has_words) {
        check_words(words);
    }
    if (has_pinned) {
        check_pinned(pinned);
    }
    Note before = copy_note(*note);
    if (has_title) {
        note->title = title;
    }
    if (has_tags) {
        note->tags = tags;
    }
    if (has_words) {
        note->words = words;
    }
    if (has_pinned) {
        note->pinned = pinned;
    }
    note->rev += 1;
    reg.touch();
    JournalEntry entry;
    entry.kind = "upd_note";
    entry.before = before;
    entry.seq = reg.rev;
    journal.record(entry);
    return {"OK UPD " + to_string(note->id) + " rev=" + to_string(note->rev) +
            " " + note_detail(*note)};
}

vector<string> OperationEngine::run_remove(const Params& params) {
    reject_unknown(params, kRmKeys);
    need(params, kRmKeys);
    i64 note_id = decode_int(params.at("note"));
    Note* note = reg.note(note_id);
    if (note == nullptr) {
        throw ProtocolError("NO_NOTE");
    }
    Note snapshot = copy_note(*note);
    reg.delete_note(note_id);
    reg.touch();
    JournalEntry entry;
    entry.kind = "rm_note";
    entry.note = snapshot.id;
    entry.before = snapshot;
    entry.seq = reg.rev;
    journal.record(entry);
    return {"OK RM " + to_string(snapshot.id) + " nb=" + to_string(snapshot.nb)};
}

vector<string> OperationEngine::run_rollback(const Params& params) {
    reject_unknown(params, kRbKeys);
    need(params, kRbKeys);
    i64 steps = decode_int(params.at("steps"));
    i64 done = journal.undo(reg, steps);
    reg.touch();
    return {"OK RB " + to_string(done) + " rev=" + to_string(reg.rev)};
}
