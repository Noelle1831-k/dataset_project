#include "common.hpp"

using namespace std;
using namespace engine;

namespace engine {

namespace {

void assign_field(Record &record, const string &name, i64 value) {
    if (name == "time") {
        record.time = value;
    } else if (name == "space") {
        record.space = value;
    } else if (name == "loops") {
        record.loops = value;
    } else {
        record.depth = value;
    }
}

}  // namespace

vector<string> Engine::run_register(const Fields &fields) {
    reject_extra(fields, {"id", "lang", "time", "space", "loops", "depth"});
    i64 rid = decode_int(require_field(fields, "id"), 1, 99999);
    string lang = require_choice(fields, "lang", {"PY", "JS", "CPP", "C"});
    i64 time = decode_int(require_field(fields, "time"), 1, 2000000000);
    i64 space = decode_int(require_field(fields, "space"), 0, 1000000000);
    i64 loops = decode_int(require_field(fields, "loops"), 0, 12);
    i64 depth = decode_int(require_field(fields, "depth"), 0, 32);
    if (registry_.contains(rid)) {
        throw Fault("DUPLICATE");
    }
    Record record = build_record(rid, lang, time, space, loops, depth, registry_.next_seq());
    registry_.add(record);
    journal_.push(EntryKind::Register, rid, nullptr, &record);
    registry_.count_mutation();
    vector<string> lines;
    lines.push_back("OK REGISTER " + to_string(rid) + " eff=" + to_string(efficiency(record)) +
                    " class=" + classify(record.time) + " seq=" + to_string(record.seq));
    return lines;
}

vector<string> Engine::run_update(const Fields &fields) {
    reject_extra(fields, {"id", "field", "value"});
    i64 rid = decode_int(require_field(fields, "id"), 1, 99999);
    string name = require_field(fields, "field");
    for (char &ch : name) {
        ch = static_cast<char>(tolower(static_cast<unsigned char>(ch)));
    }
    if (name != "time" && name != "space" && name != "loops" && name != "depth") {
        throw Fault("IMMUTABLE");
    }
    Record *record = registry_.get_mut(rid);
    if (record == nullptr) {
        throw Fault("NOT_FOUND");
    }
    i64 low = 0;
    i64 high = 1000000000;
    if (name == "time") {
        low = 1;
        high = 2000000000;
    } else if (name == "loops") {
        high = 12;
    } else if (name == "depth") {
        high = 32;
    }
    i64 value = decode_int(require_field(fields, "value"), low, high);
    Record before = *record;
    assign_field(*record, name, value);
    journal_.push(EntryKind::Update, rid, &before, record);
    registry_.count_mutation();
    vector<string> lines;
    lines.push_back("OK UPDATE " + to_string(rid) + " " + name + "=" + to_string(value) +
                    " eff=" + to_string(efficiency(*record)));
    return lines;
}

vector<string> Engine::run_remove(const Fields &fields) {
    reject_extra(fields, {"id"});
    i64 rid = decode_int(require_field(fields, "id"), 1, 99999);
    const Record *found = registry_.get(rid);
    if (found == nullptr) {
        throw Fault("NOT_FOUND");
    }
    Record before = *found;
    registry_.remove(rid);
    journal_.push(EntryKind::Remove, rid, &before, nullptr);
    registry_.count_mutation();
    vector<string> lines;
    lines.push_back("OK REMOVE " + to_string(rid));
    return lines;
}

vector<string> Engine::run_rollback(const Fields &fields) {
    reject_extra(fields, {"n"});
    int limit = static_cast<int>(decode_int(require_field(fields, "n"), 1, 1000));
    if (journal_.depth() == 0) {
        throw Fault("JOURNAL_EMPTY");
    }
    int undone = journal_.rollback(registry_, limit);
    vector<string> lines;
    lines.push_back("OK ROLLBACK undone=" + to_string(undone) +
                    " size=" + to_string(journal_.depth()));
    return lines;
}

}  // namespace engine
