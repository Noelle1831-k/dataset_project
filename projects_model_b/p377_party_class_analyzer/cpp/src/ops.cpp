#include "common.hpp"

namespace engine {

using namespace std;

namespace {

const int STAT_LOW = 0;
const int STAT_HIGH = 100;
const int STEP_LIMIT = 64;

const unordered_set<string> &register_keys() {
    static const unordered_set<string> keys = {"id", "class", "atk", "def", "sup"};
    return keys;
}

const unordered_set<string> &update_keys() {
    static const unordered_set<string> keys = {"id", "field", "value"};
    return keys;
}

const unordered_set<string> &remove_keys() {
    static const unordered_set<string> keys = {"id"};
    return keys;
}

const unordered_set<string> &rollback_keys() {
    static const unordered_set<string> keys = {"steps"};
    return keys;
}

const unordered_set<string> &party_keys() {
    static const unordered_set<string> keys = {"size", "min_atk", "min_sup"};
    return keys;
}

const unordered_set<string> &filter_keys() {
    static const unordered_set<string> keys = {"class", "role", "min_atk", "max_atk"};
    return keys;
}

void emit(vector<string> &out, Status status) {
    out.push_back(string("ERR ") + status_code(status));
}

bool has_key(const map<string, string> &pairs, const string &key) {
    return pairs.find(key) != pairs.end();
}

Status do_register(Registry &registry, Journal &journal, const vector<string> &args,
                   vector<string> &out) {
    map<string, string> pairs;
    Status status = lex_parse_pairs(args, register_keys(), pairs);
    if (status != Status::Ok) {
        emit(out, status);
        return status;
    }
    if (pairs.size() != register_keys().size()) {
        emit(out, Status::BadArg);
        return Status::BadArg;
    }
    int atk = 0;
    int guard = 0;
    int sup = 0;
    if (lex_decode_int(pairs["atk"], STAT_LOW, STAT_HIGH, atk) != Status::Ok ||
        lex_decode_int(pairs["def"], STAT_LOW, STAT_HIGH, guard) != Status::Ok ||
        lex_decode_int(pairs["sup"], STAT_LOW, STAT_HIGH, sup) != Status::Ok) {
        emit(out, Status::BadArg);
        return Status::BadArg;
    }
    Member member;
    status = dom_build_member(pairs["id"], pairs["class"], atk, guard, sup, member);
    if (status != Status::Ok) {
        emit(out, status);
        return status;
    }
    status = registry.add(member);
    if (status != Status::Ok) {
        emit(out, status);
        return status;
    }
    journal.record("REGISTER", nullptr, &member);
    out.push_back("OK REGISTER id=" + member.ident + " total=" + to_string(member.total()));
    return Status::Ok;
}

Status do_update(Registry &registry, Journal &journal, const vector<string> &args,
                 vector<string> &out) {
    map<string, string> pairs;
    Status status = lex_parse_pairs(args, update_keys(), pairs);
    if (status != Status::Ok) {
        emit(out, status);
        return status;
    }
    if (pairs.size() != update_keys().size()) {
        emit(out, Status::BadArg);
        return Status::BadArg;
    }
    string field = pairs["field"];
    for (char &ch : field) {
        ch = static_cast<char>(tolower(static_cast<unsigned char>(ch)));
    }
    if (!dom_valid_field(field)) {
        emit(out, Status::BadArg);
        return Status::BadArg;
    }
    const Member *found = registry.find(pairs["id"]);
    if (found == nullptr) {
        emit(out, Status::NotFound);
        return Status::NotFound;
    }
    Member current = *found;
    Member updated;
    string label;
    bool unchanged = false;
    if (field == "class") {
        string klass;
        if (!dom_normalize_class(pairs["value"], klass)) {
            emit(out, Status::BadValue);
            return Status::BadValue;
        }
        updated = dom_with_class(current, klass);
        label = klass;
        unchanged = updated.klass == current.klass;
    } else {
        int value = 0;
        if (lex_decode_int(pairs["value"], STAT_LOW, STAT_HIGH, value) != Status::Ok) {
            emit(out, Status::BadArg);
            return Status::BadArg;
        }
        updated = dom_with_number(current, field, value);
        label = to_string(value);
        unchanged = dom_number_field(current, field) == value;
    }
    if (!unchanged) {
        registry.replace(updated);
        journal.record("UPDATE", &current, &updated);
    }
    out.push_back("OK UPDATE id=" + current.ident + " field=" + field + " value=" + label);
    return Status::Ok;
}

Status do_remove(Registry &registry, Journal &journal, const vector<string> &args,
                 vector<string> &out) {
    map<string, string> pairs;
    Status status = lex_parse_pairs(args, remove_keys(), pairs);
    if (status != Status::Ok) {
        emit(out, status);
        return status;
    }
    if (pairs.size() != remove_keys().size()) {
        emit(out, Status::BadArg);
        return Status::BadArg;
    }
    Member removed;
    if (!registry.remove(pairs["id"], removed)) {
        emit(out, Status::NotFound);
        return Status::NotFound;
    }
    journal.record("REMOVE", &removed, nullptr);
    out.push_back("OK REMOVE id=" + removed.ident + " total=" + to_string(registry.size()));
    return Status::Ok;
}

Status do_rollback(Registry &registry, Journal &journal, const vector<string> &args,
                   vector<string> &out) {
    map<string, string> pairs;
    Status status = lex_parse_pairs(args, rollback_keys(), pairs);
    if (status != Status::Ok) {
        emit(out, status);
        return status;
    }
    int steps = 1;
    if (has_key(pairs, "steps")) {
        if (lex_decode_int(pairs["steps"], 1, STEP_LIMIT, steps) != Status::Ok) {
            emit(out, Status::BadArg);
            return Status::BadArg;
        }
    }
    if (journal.empty()) {
        emit(out, Status::JournalEmpty);
        return Status::JournalEmpty;
    }
    string last;
    size_t done = journal.undo(registry, static_cast<size_t>(steps), last);
    out.push_back("ROLLBACK undone=" + to_string(done) + " depth=" +
                  to_string(journal.depth()) + " last=" + last);
    return Status::Ok;
}

Status do_party(Registry &registry, const vector<string> &args, vector<string> &out) {
    map<string, string> pairs;
    Status status = lex_parse_pairs(args, party_keys(), pairs);
    if (status != Status::Ok) {
        emit(out, status);
        return status;
    }
    if (!has_key(pairs, "size")) {
        emit(out, Status::BadArg);
        return Status::BadArg;
    }
    int size = 0;
    if (lex_decode_int(pairs["size"], 1, 4, size) != Status::Ok) {
        emit(out, Status::BadArg);
        return Status::BadArg;
    }
    int min_atk = 0;
    int min_sup = 0;
    const int *atk_ptr = nullptr;
    const int *sup_ptr = nullptr;
    if (has_key(pairs, "min_atk")) {
        if (lex_decode_int(pairs["min_atk"], STAT_LOW, STAT_HIGH, min_atk) != Status::Ok) {
            emit(out, Status::BadArg);
            return Status::BadArg;
        }
        atk_ptr = &min_atk;
    }
    if (has_key(pairs, "min_sup")) {
        if (lex_decode_int(pairs["min_sup"], STAT_LOW, STAT_HIGH, min_sup) != Status::Ok) {
            emit(out, Status::BadArg);
            return Status::BadArg;
        }
        sup_ptr = &min_sup;
    }
    vector<Member> candidates = srch_filter(registry.members(), nullptr, nullptr, atk_ptr, nullptr);
    if (sup_ptr != nullptr) {
        vector<Member> kept;
        for (const Member &member : candidates) {
            if (member.sup >= min_sup) {
                kept.push_back(member);
            }
        }
        candidates = kept;
    }
    vector<string> ids;
    i64 score = 0;
    status = srch_best_party(candidates, size, ids, score);
    if (status != Status::Ok) {
        emit(out, status);
        return status;
    }
    string joined;
    for (size_t index = 0; index < ids.size(); ++index) {
        if (index > 0) {
            joined.push_back(',');
        }
        joined += ids[index];
    }
    out.push_back("OK PARTY size=" + to_string(size) + " score=" + to_string(score) +
                  " ids=" + joined);
    return Status::Ok;
}

Status do_filter(Registry &registry, const vector<string> &args, vector<string> &out) {
    map<string, string> pairs;
    Status status = lex_parse_pairs(args, filter_keys(), pairs);
    if (status != Status::Ok) {
        emit(out, status);
        return status;
    }
    string klass;
    string role;
    int low = 0;
    int high = 0;
    const string *klass_ptr = nullptr;
    const string *role_ptr = nullptr;
    const int *low_ptr = nullptr;
    const int *high_ptr = nullptr;
    if (has_key(pairs, "class")) {
        if (!dom_normalize_class(pairs["class"], klass)) {
            emit(out, Status::BadValue);
            return Status::BadValue;
        }
        klass_ptr = &klass;
    }
    if (has_key(pairs, "role")) {
        role = pairs["role"];
        for (char &ch : role) {
            ch = static_cast<char>(tolower(static_cast<unsigned char>(ch)));
        }
        if (!dom_valid_role(role)) {
            emit(out, Status::BadValue);
            return Status::BadValue;
        }
        role_ptr = &role;
    }
    if (has_key(pairs, "min_atk")) {
        if (lex_decode_int(pairs["min_atk"], STAT_LOW, STAT_HIGH, low) != Status::Ok) {
            emit(out, Status::BadArg);
            return Status::BadArg;
        }
        low_ptr = &low;
    }
    if (has_key(pairs, "max_atk")) {
        if (lex_decode_int(pairs["max_atk"], STAT_LOW, STAT_HIGH, high) != Status::Ok) {
            emit(out, Status::BadArg);
            return Status::BadArg;
        }
        high_ptr = &high;
    }
    if (low_ptr != nullptr && high_ptr != nullptr && low > high) {
        emit(out, Status::BadArg);
        return Status::BadArg;
    }
    vector<Member> selected = srch_filter(registry.members(), klass_ptr, role_ptr, low_ptr, high_ptr);
    out.push_back("FILTER count=" + to_string(selected.size()));
    for (const Member &member : selected) {
        out.push_back(dom_member_line(member));
    }
    return Status::Ok;
}

}  // namespace

Status Service::handle(const string &command, const vector<string> &args,
                       vector<string> &out, bool &stop) {
    stop = false;
    if (command == "REGISTER") {
        return do_register(registry, journal, args, out);
    }
    if (command == "UPDATE") {
        return do_update(registry, journal, args, out);
    }
    if (command == "REMOVE") {
        return do_remove(registry, journal, args, out);
    }
    if (command == "ROLLBACK") {
        return do_rollback(registry, journal, args, out);
    }
    if (command == "PARTY") {
        return do_party(registry, args, out);
    }
    if (command == "FILTER") {
        return do_filter(registry, args, out);
    }
    if (command == "REPORT") {
        if (!args.empty()) {
            emit(out, Status::BadArg);
            return Status::BadArg;
        }
        out.push_back(met_report_line(registry));
        return Status::Ok;
    }
    if (command == "EXIT" || command == "QUIT") {
        out.push_back("BYE");
        stop = true;
        return Status::Ok;
    }
    emit(out, Status::UnknownCommand);
    return Status::UnknownCommand;
}

}  // namespace engine
