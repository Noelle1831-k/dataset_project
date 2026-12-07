#include "common.hpp"

using namespace std;
using namespace engine;

namespace {

bool typed_field(const string& field, const string& text, string& name_value,
                 int& role_value, i64& number_value, bool& is_name, bool& is_role) {
    is_name = false;
    is_role = false;
    if (field == "name") {
        if (!valid_name(text)) {
            return false;
        }
        name_value = text;
        is_name = true;
        return true;
    }
    if (field == "role") {
        role_value = role_from_text(text);
        if (role_value < 0) {
            return false;
        }
        is_role = true;
        return true;
    }
    if (field == "weight") {
        return parse_decimal10(text, 100, 5000, number_value);
    }
    if (field == "height") {
        int parsed = 0;
        if (!parse_int(text, 30, 250, parsed)) {
            return false;
        }
        number_value = parsed;
        return true;
    }
    if (field == "goal") {
        int parsed = 0;
        if (!parse_int(text, 0, 50000, parsed)) {
            return false;
        }
        number_value = parsed;
        return true;
    }
    return false;
}

}  // namespace

OperationEngine::OperationEngine(Repository& repository, JournalLog& journal)
    : repo_(repository), journal_(journal) {}

Repository& OperationEngine::repository() {
    return repo_;
}

string OperationEngine::handle_register(const Args& args) {
    if (!exact_keys(args, {"id", "name", "age", "role", "weight", "height"}, {"goal"})) {
        return "ERR SYNTAX";
    }
    const string member_id = args.at("id");
    if (!valid_id(member_id) || !valid_name(args.at("name"))) {
        return "ERR BAD_ARG";
    }
    int age = 0;
    int weight_height = 0;
    int goal = 0;
    int role = role_from_text(args.at("role"));
    i64 weight10 = 0;
    const string goal_text = args.count("goal") != 0 ? args.at("goal") : "8000";
    if (!parse_int(args.at("age"), 0, 120, age) ||
        role < 0 ||
        !parse_decimal10(args.at("weight"), 100, 5000, weight10) ||
        !parse_int(args.at("height"), 30, 250, weight_height) ||
        !parse_int(goal_text, 0, 50000, goal)) {
        return "ERR BAD_ARG";
    }
    if (repo_.find_member(member_id) != nullptr) {
        return "ERR DUPLICATE";
    }
    if (repo_.member_count() >= static_cast<size_t>(MAX_MEMBERS)) {
        return "ERR FULL";
    }
    journal_.record("REGISTER", repo_.snapshot());
    Member member;
    member.id = member_id;
    member.name = args.at("name");
    member.age = age;
    member.role = role;
    member.weight10 = weight10;
    member.height_cm = weight_height;
    member.goal = goal;
    repo_.add_member(member);
    return "OK REGISTERED id=" + member_id + " role=" + args.at("role");
}

string OperationEngine::handle_update(const Args& args) {
    if (!exact_keys(args, {"id", "field", "value"})) {
        return "ERR SYNTAX";
    }
    Member* member = repo_.find_member(args.at("id"));
    if (member == nullptr) {
        return "ERR NOT_FOUND";
    }
    string name_value;
    int role_value = -1;
    i64 number_value = 0;
    bool is_name = false;
    bool is_role = false;
    if (!typed_field(args.at("field"), args.at("value"), name_value, role_value,
                     number_value, is_name, is_role)) {
        return "ERR BAD_ARG";
    }
    journal_.record("UPDATE", repo_.snapshot());
    if (args.at("field") == "weight") {
        member->weight10 = number_value;
    } else if (args.at("field") == "height") {
        member->height_cm = static_cast<int>(number_value);
    } else if (is_name) {
        member->name = name_value;
    } else if (is_role) {
        member->role = role_value;
    } else {
        member->goal = number_value;
    }
    return "OK UPDATED id=" + member->id + " field=" + args.at("field");
}

string OperationEngine::handle_remove(const Args& args) {
    if (!exact_keys(args, {"id"})) {
        return "ERR SYNTAX";
    }
    Member* member = repo_.find_member(args.at("id"));
    if (member == nullptr) {
        return "ERR NOT_FOUND";
    }
    const string member_id = member->id;
    journal_.record("REMOVE", repo_.snapshot());
    repo_.remove_member(member_id);
    return "OK REMOVED id=" + member_id;
}

string OperationEngine::handle_log(const Args& args) {
    if (!exact_keys(args, {"id", "metric", "value", "day"})) {
        return "ERR SYNTAX";
    }
    Member* member = repo_.find_member(args.at("id"));
    if (member == nullptr) {
        return "ERR NOT_FOUND";
    }
    const string metric = args.at("metric");
    if (metric != "weight" && metric != "height" && metric != "bp_sys" &&
        metric != "bp_dia" && metric != "steps") {
        return "ERR BAD_ARG";
    }
    int day = 0;
    if (!parse_int(args.at("day"), 1, 365, day)) {
        return "ERR BAD_ARG";
    }
    i64 parsed = 0;
    bool ok = false;
    if (metric == "weight") {
        ok = parse_decimal10(args.at("value"), 100, 5000, parsed);
    } else {
        int integer_value = 0;
        if (metric == "height") {
            ok = parse_int(args.at("value"), 30, 250, integer_value);
        } else if (metric == "steps") {
            ok = parse_int(args.at("value"), 0, 50000, integer_value);
        } else if (metric == "bp_sys") {
            ok = parse_int(args.at("value"), 50, 250, integer_value);
        } else {
            ok = parse_int(args.at("value"), 30, 150, integer_value);
        }
        parsed = integer_value;
    }
    if (!ok) {
        return "ERR BAD_ARG";
    }
    journal_.record("LOG", repo_.snapshot());
    if (metric == "weight") {
        member->weight10 = parsed;
    } else if (metric == "height") {
        member->height_cm = static_cast<int>(parsed);
    } else if (metric == "steps") {
        member->steps = static_cast<int>(parsed);
    } else if (metric == "bp_sys") {
        member->bp_sys = static_cast<int>(parsed);
    } else {
        member->bp_dia = static_cast<int>(parsed);
    }
    member->logs += 1;
    return "OK LOG id=" + member->id + " metric=" + metric +
           " value=" + args.at("value") + " day=" + to_string(day);
}

string OperationEngine::handle_schedule(const Args& args) {
    if (!exact_keys(args, {"id", "kind", "day", "title"})) {
        return "ERR SYNTAX";
    }
    Member* member = repo_.find_member(args.at("id"));
    if (member == nullptr) {
        return "ERR NOT_FOUND";
    }
    if ((args.at("kind") != "appt" && args.at("kind") != "med") ||
        !valid_name(args.at("title"))) {
        return "ERR BAD_ARG";
    }
    int day = 0;
    if (!parse_int(args.at("day"), 1, 365, day)) {
        return "ERR BAD_ARG";
    }
    for (const Appointment& row : repo_.appointments_for(member->id)) {
        if (row.kind == args.at("kind") && row.day == day && row.title == args.at("title")) {
            return "ERR DUPLICATE";
        }
    }
    journal_.record("SCHEDULE", repo_.snapshot());
    Appointment row = repo_.schedule(member->id, args.at("kind"), day, args.at("title"));
    return "OK SCHEDULED seq=" + to_string(row.seq) + " id=" + member->id +
           " kind=" + row.kind + " day=" + to_string(row.day) +
           " title=" + row.title;
}

string OperationEngine::handle_rollback(const Args& args) {
    if (!exact_keys(args, {"steps"})) {
        return "ERR SYNTAX";
    }
    int steps = 0;
    if (!parse_int(args.at("steps"), 1, 64, steps)) {
        return "ERR BAD_ARG";
    }
    string label;
    Snapshot restored;
    if (!journal_.undo(steps, label, restored)) {
        return "ERR EMPTY";
    }
    repo_.restore(restored);
    return "OK ROLLBACK steps=" + to_string(steps) + " label=" + label +
           " members=" + to_string(repo_.member_count());
}
