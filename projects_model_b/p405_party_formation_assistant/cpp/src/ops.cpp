#include "../src/common.hpp"
using namespace std;
using namespace engine;

namespace engine {

namespace {
Result fail(Status status, const string &code, const string &detail) {
    Result result;
    result.ok = false;
    result.status = status;
    result.line = "ERR " + code + " " + detail;
    return result;
}

Result pass(const string &line) {
    Result result;
    result.ok = true;
    result.status = Status::Ok;
    result.line = line;
    return result;
}

int sign_free_diff(i64 left, i64 right) {
    return static_cast<int>(left >= right ? left - right : right - left);
}

vector<string> split_members(const string &blob) {
    vector<string> members;
    string current;
    for (size_t i = 0; i < blob.size(); ++i) {
        if (blob[i] == ',') {
            members.push_back(current);
            current.clear();
            continue;
        }
        current.push_back(blob[i]);
    }
    members.push_back(current);
    return members;
}
}  // namespace

Result ops_register(OpEngine &eng, const ParsedLine &line) {
    string extra;
    if (!lex_check_keys(line, {"cid", "role", "power", "synergy", "tier"}, extra)) {
        return fail(Status::BadArg, "SYNTAX", "key=" + extra);
    }
    const Arg *cid_arg = lex_find_arg(line, "cid");
    if (cid_arg == nullptr || !lex_valid_id(cid_arg->value)) {
        return fail(Status::BadArg, "BAD_ARG", "cid");
    }
    string role;
    if (!lex_role_arg(line, role)) {
        return fail(Status::BadArg, "BAD_ARG", "role");
    }
    i64 power = 0;
    if (!lex_int_arg(line, "power", power) || !dom_stat_in_range(power)) {
        return fail(Status::BadArg, "BAD_ARG", "power");
    }
    i64 synergy = 0;
    if (!lex_int_arg(line, "synergy", synergy) || !dom_stat_in_range(synergy)) {
        return fail(Status::BadArg, "BAD_ARG", "synergy");
    }
    i64 tier = 0;
    if (!lex_int_arg(line, "tier", tier) || !dom_tier_in_range(tier)) {
        return fail(Status::BadArg, "BAD_ARG", "tier");
    }
    if (reg_find_char(*eng.reg, cid_arg->value) != nullptr) {
        return fail(Status::BadArg, "DUP_ID", "cid=" + cid_arg->value);
    }
    if (eng.reg->chars.size() >= static_cast<size_t>(kMaxChars) && reg_slot_for(*eng.reg, cid_arg->value) < 0) {
        return fail(Status::BadArg, "FULL", "roster");
    }
    Character ch;
    if (!dom_build_character(cid_arg->value, role, power, synergy, tier, ch)) {
        return fail(Status::BadArg, "BAD_ARG", "record");
    }
    jrn_record(*eng.journal, *eng.reg);
    reg_add_char(*eng.reg, ch);
    return pass("OK REGISTER cid=" + cid_arg->value + " role=" + role + " total=" + to_string(reg_count_chars(*eng.reg)));
}

Result ops_update(OpEngine &eng, const ParsedLine &line) {
    string extra;
    if (!lex_check_keys(line, {"cid", "field", "value"}, extra)) {
        return fail(Status::BadArg, "SYNTAX", "key=" + extra);
    }
    const Arg *cid_arg = lex_find_arg(line, "cid");
    if (cid_arg == nullptr || !lex_valid_id(cid_arg->value)) {
        return fail(Status::BadArg, "BAD_ARG", "cid");
    }
    const Arg *field_arg = lex_find_arg(line, "field");
    string field = field_arg == nullptr ? "-" : field_arg->value;
    if (field != "power" && field != "synergy" && field != "tier") {
        return fail(Status::BadArg, "BAD_FIELD", "field=" + field);
    }
    i64 value = 0;
    if (!lex_int_arg(line, "value", value)) {
        return fail(Status::BadArg, "BAD_ARG", "value");
    }
    if (field == "tier") {
        if (!dom_tier_in_range(value)) {
            return fail(Status::BadArg, "BAD_ARG", "tier_range");
        }
    } else if (!dom_stat_in_range(value)) {
        return fail(Status::BadArg, "BAD_ARG", field + "_range");
    }
    Character *ch = reg_find_char(*eng.reg, cid_arg->value);
    if (ch == nullptr) {
        return fail(Status::NotFound, "NOT_FOUND", "cid=" + cid_arg->value);
    }
    jrn_record(*eng.journal, *eng.reg);
    if (field == "power") {
        ch->power = value;
    } else if (field == "synergy") {
        ch->synergy = value;
    } else {
        ch->tier = value;
    }
    return pass("OK UPDATE cid=" + cid_arg->value + " field=" + field + " value=" + to_string(value));
}

Result ops_remove(OpEngine &eng, const ParsedLine &line) {
    string extra;
    if (!lex_check_keys(line, {"cid"}, extra)) {
        return fail(Status::BadArg, "SYNTAX", "key=" + extra);
    }
    const Arg *cid_arg = lex_find_arg(line, "cid");
    if (cid_arg == nullptr || !lex_valid_id(cid_arg->value)) {
        return fail(Status::BadArg, "BAD_ARG", "cid");
    }
    if (reg_find_char(*eng.reg, cid_arg->value) == nullptr) {
        return fail(Status::NotFound, "NOT_FOUND", "cid=" + cid_arg->value);
    }
    jrn_record(*eng.journal, *eng.reg);
    int touched = reg_drop_char(*eng.reg, cid_arg->value);
    return pass("OK REMOVE cid=" + cid_arg->value + " parties_touched=" + to_string(touched) +
                " total=" + to_string(reg_count_chars(*eng.reg)));
}

Result ops_form(OpEngine &eng, const ParsedLine &line) {
    string extra;
    if (!lex_check_keys(line, {"pid", "members"}, extra)) {
        return fail(Status::BadArg, "SYNTAX", "key=" + extra);
    }
    const Arg *pid_arg = lex_find_arg(line, "pid");
    if (pid_arg == nullptr || !lex_valid_id(pid_arg->value)) {
        return fail(Status::BadArg, "BAD_ARG", "pid");
    }
    const Arg *blob_arg = lex_find_arg(line, "members");
    if (blob_arg == nullptr || blob_arg->value.empty()) {
        return fail(Status::BadArg, "BAD_ARG", "members");
    }
    vector<string> members = split_members(blob_arg->value);
    for (size_t i = 0; i < members.size(); ++i) {
        if (!lex_valid_id(members[i])) {
            return fail(Status::BadArg, "BAD_ARG", "member=" + members[i]);
        }
    }
    if (members.size() < 1 || members.size() > static_cast<size_t>(kMaxMembers)) {
        return fail(Status::BadArg, "RANGE", "members=" + to_string(members.size()));
    }
    vector<string> seen;
    for (size_t i = 0; i < members.size(); ++i) {
        bool duplicate = false;
        for (size_t j = 0; j < seen.size(); ++j) {
            if (seen[j] == members[i]) {
                duplicate = true;
                break;
            }
        }
        if (duplicate) {
            return fail(Status::BadArg, "DUP_MEMBER", "cid=" + members[i]);
        }
        if (reg_find_char(*eng.reg, members[i]) == nullptr) {
            return fail(Status::NotFound, "BAD_MEMBER", "cid=" + members[i]);
        }
        seen.push_back(members[i]);
    }
    if (reg_find_party(*eng.reg, pid_arg->value) != nullptr) {
        return fail(Status::BadArg, "DUP_PARTY", "pid=" + pid_arg->value);
    }
    if (eng.reg->parties.size() >= static_cast<size_t>(kMaxParties)) {
        return fail(Status::BadArg, "FULL", "parties");
    }
    Party party;
    if (!dom_build_party(pid_arg->value, members, party)) {
        return fail(Status::BadArg, "BAD_ARG", "party");
    }
    jrn_record(*eng.journal, *eng.reg);
    reg_add_party(*eng.reg, party);
    return pass("OK FORM pid=" + pid_arg->value + " members=" + to_string(members.size()));
}

Entry ops_score(const Party &party, const vector<const Character *> &members) {
    Entry entry;
    entry.pid = party.pid;
    entry.members = static_cast<i64>(members.size());
    i64 total_power = 0;
    i64 total_sync = 0;
    for (size_t i = 0; i < members.size(); ++i) {
        total_power += members[i]->power;
        total_sync += members[i]->synergy;
    }
    entry.avg_power = total_power / entry.members;
    entry.avg_sync = total_sync / entry.members;
    vector<string> roles;
    for (size_t i = 0; i < members.size(); ++i) {
        bool known = false;
        for (size_t j = 0; j < roles.size(); ++j) {
            if (roles[j] == members[i]->role) {
                known = true;
                break;
            }
        }
        if (!known) {
            roles.push_back(members[i]->role);
        }
    }
    entry.roles = static_cast<i64>(roles.size());
    i64 harmony = 0;
    for (size_t i = 0; i < members.size(); ++i) {
        for (size_t j = i + 1; j < members.size(); ++j) {
            if (sign_free_diff(members[i]->synergy, members[j]->synergy) <= 200) {
                ++harmony;
            }
        }
    }
    entry.harmony = harmony;
    entry.score = entry.avg_power * 2 + entry.avg_sync + entry.roles * 150 + entry.harmony * 40;
    return entry;
}

string ops_alerts(const Entry &entry) {
    vector<string> tags;
    if (entry.avg_power < 300) {
        tags.push_back("LOW_POWER");
    }
    if (entry.roles < 3) {
        tags.push_back("ROLE_IMBALANCE");
    }
    if (entry.harmony == 0 && entry.members >= 2) {
        tags.push_back("NO_SYNERGY");
    }
    if (tags.empty()) {
        return "NONE";
    }
    string joined = tags[0];
    for (size_t i = 1; i < tags.size(); ++i) {
        joined += "+" + tags[i];
    }
    return joined;
}

string ops_render_eval(const Entry &entry) {
    return "OK EVAL pid=" + entry.pid + " score=" + to_string(entry.score) +
           " avg_power=" + to_string(entry.avg_power) + " avg_sync=" + to_string(entry.avg_sync) +
           " roles=" + to_string(entry.roles) + " harmony=" + to_string(entry.harmony) +
           " members=" + to_string(entry.members) + " alerts=" + ops_alerts(entry);
}
}  // namespace engine
