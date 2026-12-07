#include "common.hpp"

using namespace std;

namespace engine {

Status checkFields(const Entry &entry) {
    if (!contains(KINDS, entry.kind) || !contains(CYCLES, entry.cycle) ||
        !contains(STATUSES, entry.status)) {
        return Status::BadArg;
    }
    if (entry.name.empty()) return Status::BadArg;
    if (entry.amount < AMOUNT_MIN || entry.amount > AMOUNT_MAX) return Status::Range;
    if (entry.day < DAY_MIN || entry.day > DAY_MAX) return Status::Range;
    if (entry.cycle == CYCLE_MONTHLY && entry.month != 0) return Status::Range;
    if (entry.cycle == CYCLE_ONCE && (entry.month < 1 || entry.month > MONTH_MAX)) {
        return Status::Range;
    }
    return Status::Ok;
}

Status buildEntry(const Entry &candidate, Entry &out) {
    Status code = checkFields(candidate);
    if (code != Status::Ok) return code;
    out = candidate;
    return Status::Ok;
}

Status applyPatch(const Entry &entry, const string &field, const string &raw, Entry &out) {
    if (!contains(FIELDS, field)) return Status::BadArg;
    Entry patched = entry;
    if (field == "name") {
        if (!validName(raw)) return Status::Syntax;
        patched.name = raw;
    } else if (field == "amount") {
        i64 value = 0;
        Status code = decodeInt(raw, value);
        if (code != Status::Ok) return code;
        patched.amount = value;
    } else if (field == "day") {
        i64 value = 0;
        Status code = decodeInt(raw, value);
        if (code != Status::Ok) return code;
        patched.day = static_cast<int>(value);
    } else if (field == "month") {
        i64 value = 0;
        Status code = decodeInt(raw, value);
        if (code != Status::Ok) return code;
        patched.month = static_cast<int>(value);
    } else if (field == "cycle") {
        patched.cycle = raw;
    } else {
        patched.status = raw;
    }
    Status code = checkFields(patched);
    if (code != Status::Ok) return code;
    out = patched;
    return Status::Ok;
}

bool inMonthScope(const Entry &entry, int month) {
    if (entry.cycle == CYCLE_MONTHLY) return true;
    return entry.month == month;
}

string renderEntry(const Entry &entry) {
    string line = "id=" + entry.entryId + " kind=" + entry.kind + " name=" + entry.name;
    line += " amount=" + to_string(entry.amount);
    line += " day=" + to_string(entry.day);
    line += " cycle=" + entry.cycle;
    line += " month=" + to_string(entry.month);
    line += " status=" + entry.status;
    return line;
}

} // namespace engine
