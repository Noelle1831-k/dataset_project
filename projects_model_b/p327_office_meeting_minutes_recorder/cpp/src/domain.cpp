#include "common.hpp"

using namespace std;
using namespace engine;

namespace {

const vector<string> kRegisterRequired = {
    "id", "title", "dept", "date", "duration", "attendees"
};
const vector<string> kRegisterOptional = {"owner", "actions", "decisions"};
const vector<string> kMutable = {
    "title", "dept", "owner", "date", "duration", "attendees",
    "actions", "decisions", "status"
};

string date_text(i64 date) {
    string text = to_string(date);
    while (text.size() < 8) {
        text.insert(text.begin(), '0');
    }
    return text;
}

}  // namespace

i64 Record::score() const {
    return (600 * actions + 400 * decisions + 25 * attendees) * 1000 / (duration + 30);
}

i64 Record::density() const {
    return actions * 10000 / duration;
}

string Record::row() const {
    ostringstream out;
    out << "ROW id=" << id << " title=" << title << " dept=" << dept
        << " owner=" << owner << " date=" << date_text(date)
        << " duration=" << duration << " attendees=" << attendees
        << " actions=" << actions << " decisions=" << decisions
        << " status=" << status << " version=" << version << " score=" << score();
    return out.str();
}

string Record::detail() const {
    ostringstream out;
    out << "id=" << id << " title=" << title << " dept=" << dept
        << " owner=" << owner << " date=" << date_text(date)
        << " duration=" << duration << " attendees=" << attendees
        << " actions=" << actions << " decisions=" << decisions
        << " status=" << status << " version=" << version;
    return out.str();
}

void engine::assign_field(Record &record, const string &name, const string &text) {
    if (name == "id") {
        record.id = valid_name(text, 16);
    } else if (name == "title") {
        record.title = valid_name(text, 32);
    } else if (name == "dept") {
        record.dept = valid_name(text, 24);
    } else if (name == "owner") {
        record.owner = valid_name(text, 24);
    } else if (name == "date") {
        record.date = parse_date(text);
    } else if (name == "duration") {
        record.duration = parse_int(text, 1, 1440);
    } else if (name == "attendees") {
        record.attendees = parse_int(text, 1, 500);
    } else if (name == "actions") {
        record.actions = parse_int(text, 0, 100000);
    } else if (name == "decisions") {
        record.decisions = parse_int(text, 0, 100000);
    } else if (name == "status") {
        if (text != "draft" && text != "held" && text != "closed") {
            throw ProtocolError(Status::BadArg, "bad-status");
        }
        record.status = text;
    } else {
        throw ProtocolError(Status::BadArg, "unknown-field");
    }
}

Record engine::build_record(const Args &args) {
    for (const auto &entry : args) {
        bool known = false;
        for (const string &key : kRegisterRequired) {
            known = known || entry.first == key;
        }
        for (const string &key : kRegisterOptional) {
            known = known || entry.first == key;
        }
        if (!known) {
            throw ProtocolError(Status::BadArg, "unknown-register-field");
        }
    }
    for (const string &key : kRegisterRequired) {
        if (!has_arg(args, key)) {
            throw ProtocolError(Status::BadArg, "missing-field");
        }
    }
    Record record;
    record.owner = "na";
    for (const string &key : kRegisterRequired) {
        assign_field(record, key, *find_arg(args, key));
    }
    if (const string *value = find_arg(args, "owner")) {
        assign_field(record, "owner", *value);
    }
    if (const string *value = find_arg(args, "actions")) {
        assign_field(record, "actions", *value);
    }
    if (const string *value = find_arg(args, "decisions")) {
        assign_field(record, "decisions", *value);
    }
    record.status = "draft";
    record.version = 1;
    return record;
}

Record engine::apply_update(const Record &record, const Args &args) {
    if (record.status == "closed") {
        throw ProtocolError(Status::Locked, "closed-record");
    }
    Record amended = record;
    for (const auto &entry : args) {
        if (entry.first == "id") {
            throw ProtocolError(Status::BadArg, "id-immutable");
        }
        bool allowed = false;
        for (const string &key : kMutable) {
            allowed = allowed || entry.first == key;
        }
        if (!allowed) {
            throw ProtocolError(Status::BadArg, "unknown-update-field");
        }
        assign_field(amended, entry.first, entry.second);
    }
    if (args.empty()) {
        throw ProtocolError(Status::BadArg, "no-update-fields");
    }
    if (has_arg(args, "status")) {
        const string &next = *find_arg(args, "status");
        bool legal = (record.status == "draft" && next == "held") ||
                     (record.status == "held" && next == "closed");
        if (!legal) {
            throw ProtocolError(Status::Transition, "status-order");
        }
    }
    amended.version = record.version + 1;
    return amended;
}
