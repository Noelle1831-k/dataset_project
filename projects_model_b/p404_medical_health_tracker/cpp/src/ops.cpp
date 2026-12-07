#include "common.hpp"

namespace engine {
using namespace std;

namespace {

vector<string> error_line(Status status) {
    return vector<string>{status_text(status)};
}

bool is_sex(const string &value) {
    static const vector<string> allowed = {"M", "F", "X"};
    return find(allowed.begin(), allowed.end(), value) != allowed.end();
}

}  // namespace

OperationEngine::OperationEngine(Registry &registry, JournalLog &journal)
    : registry_(registry), journal_(journal) {
    handlers_ = {
        {"REGISTER", &OperationEngine::register_user},
        {"LOG", &OperationEngine::log_metric},
        {"UPDATE", &OperationEngine::update_metric},
        {"REMOVE", &OperationEngine::remove_user},
        {"FILTER", &OperationEngine::filter_users},
        {"LEADERBOARD", &OperationEngine::leaderboard},
        {"REPORT", &OperationEngine::report_user},
        {"ROLLBACK", &OperationEngine::rollback},
    };
}

vector<string> OperationEngine::handle(const ParsedLine &parsed) {
    auto found = handlers_.find(parsed.command);
    if (found == handlers_.end()) {
        return error_line(Status::Syntax);
    }
    Handler handler = found->second;
    return (this->*handler)(parsed.fields);
}

vector<string> OperationEngine::register_user(const FieldMap &fields) {
    Status err = validate_keys(fields, {"id", "name", "age", "sex"});
    if (err != Status::Ok) {
        return error_line(err);
    }
    const string &uid = fields.at("id");
    const string &name = fields.at("name");
    if (!is_identifier(uid, 16) || !is_identifier(name, 24)) {
        return error_line(Status::BadArg);
    }
    i64 age_value = 0;
    if (!decode_int(fields.at("age"), age_value)) {
        return error_line(Status::Syntax);
    }
    if (age_value < 0 || age_value > 120) {
        return error_line(Status::Range);
    }
    if (!is_sex(fields.at("sex"))) {
        return error_line(Status::BadArg);
    }
    if (registry_.has(uid)) {
        return error_line(Status::Exists);
    }
    if (registry_.count() >= kMaxUsers) {
        return error_line(Status::Full);
    }
    int age = static_cast<int>(age_value);
    err = registry_.add(build_user(uid, name, age, fields.at("sex")));
    if (err != Status::Ok) {
        return error_line(err);
    }
    journal_.capture();
    return vector<string>{"OK REGISTER id=" + uid};
}

vector<string> OperationEngine::log_metric(const FieldMap &fields) {
    Status err = validate_keys(fields, {"id", "metric", "value"});
    if (err != Status::Ok) {
        return error_line(err);
    }
    const string &uid = fields.at("id");
    const string &metric = fields.at("metric");
    if (!is_identifier(uid, 16)) {
        return error_line(Status::BadArg);
    }
    i64 value = 0;
    if (!decode_int(fields.at("value"), value)) {
        return error_line(Status::Syntax);
    }
    err = check_metric(metric, value);
    if (err != Status::Ok) {
        return error_line(err);
    }
    User *user = registry_.find(uid);
    if (user == nullptr) {
        return error_line(Status::NotFound);
    }
    err = add_record(*user, metric, value);
    if (err != Status::Ok) {
        return error_line(err);
    }
    journal_.capture();
    return vector<string>{"OK LOG id=" + uid + " metric=" + metric +
                          " value=" + to_string(value)};
}

vector<string> OperationEngine::update_metric(const FieldMap &fields) {
    Status err = validate_keys(fields, {"id", "metric", "value"});
    if (err != Status::Ok) {
        return error_line(err);
    }
    const string &uid = fields.at("id");
    const string &metric = fields.at("metric");
    if (!is_identifier(uid, 16)) {
        return error_line(Status::BadArg);
    }
    i64 value = 0;
    if (!decode_int(fields.at("value"), value)) {
        return error_line(Status::Syntax);
    }
    err = check_metric(metric, value);
    if (err != Status::Ok) {
        return error_line(err);
    }
    User *user = registry_.find(uid);
    if (user == nullptr) {
        return error_line(Status::NotFound);
    }
    Record *record = latest_record(*user, metric);
    if (record == nullptr) {
        return error_line(Status::NoRecord);
    }
    record->value = value;
    journal_.capture();
    return vector<string>{"OK UPDATE id=" + uid + " metric=" + metric +
                          " value=" + to_string(value)};
}

vector<string> OperationEngine::remove_user(const FieldMap &fields) {
    Status err = validate_keys(fields, {"id"});
    if (err != Status::Ok) {
        return error_line(err);
    }
    const string &uid = fields.at("id");
    if (!is_identifier(uid, 16)) {
        return error_line(Status::BadArg);
    }
    err = registry_.remove(uid);
    if (err != Status::Ok) {
        return error_line(err);
    }
    journal_.capture();
    return vector<string>{"OK REMOVE id=" + uid};
}

vector<string> OperationEngine::filter_users(const FieldMap &fields) {
    Status err = validate_keys(fields, {"metric", "min", "max"}, {"sort"});
    if (err != Status::Ok) {
        return error_line(err);
    }
    const string &metric = fields.at("metric");
    i64 bound_low = 0;
    i64 bound_high = 0;
    if (!metric_bounds(metric, bound_low, bound_high)) {
        return error_line(Status::BadArg);
    }
    i64 low = 0;
    i64 high = 0;
    if (!decode_int(fields.at("min"), low) ||
        !decode_int(fields.at("max"), high)) {
        return error_line(Status::Syntax);
    }
    if (low < bound_low || high > bound_high || low > high) {
        return error_line(Status::Range);
    }
    string order = "asc";
    auto found = fields.find("sort");
    if (found != fields.end()) {
        order = found->second;
    }
    if (order != "asc" && order != "desc") {
        return error_line(Status::BadArg);
    }
    return filter_rows(registry_, metric, low, high, order);
}

vector<string> OperationEngine::leaderboard(const FieldMap &fields) {
    Status err = validate_keys(fields, {"metric"}, {"top"});
    if (err != Status::Ok) {
        return error_line(err);
    }
    const string &metric = fields.at("metric");
    i64 bound_low = 0;
    i64 bound_high = 0;
    if (!metric_bounds(metric, bound_low, bound_high)) {
        return error_line(Status::BadArg);
    }
    i64 top_value = 3;
    auto found = fields.find("top");
    if (found != fields.end() && !decode_int(found->second, top_value)) {
        return error_line(Status::Syntax);
    }
    if (top_value < 1 || top_value > 10) {
        return error_line(Status::Range);
    }
    return leaderboard_rows(registry_, metric, static_cast<int>(top_value));
}

vector<string> OperationEngine::report_user(const FieldMap &fields) {
    Status err = validate_keys(fields, {"id"});
    if (err != Status::Ok) {
        return error_line(err);
    }
    const string &uid = fields.at("id");
    if (!is_identifier(uid, 16)) {
        return error_line(Status::BadArg);
    }
    const User *user = registry_.find(uid);
    if (user == nullptr) {
        return error_line(Status::NotFound);
    }
    return vector<string>{build_report(*user)};
}

vector<string> OperationEngine::rollback(const FieldMap &fields) {
    Status err = validate_keys(fields, {"n"});
    if (err != Status::Ok) {
        return error_line(err);
    }
    i64 steps = 0;
    if (!decode_int(fields.at("n"), steps)) {
        return error_line(Status::Syntax);
    }
    if (steps < 1 || steps > 64) {
        return error_line(Status::Range);
    }
    if (!journal_.rollback(static_cast<int>(steps))) {
        return error_line(Status::Range);
    }
    return vector<string>{"OK ROLLBACK n=" + to_string(steps) +
                          " users=" + to_string(registry_.count())};
}

}  // namespace engine
