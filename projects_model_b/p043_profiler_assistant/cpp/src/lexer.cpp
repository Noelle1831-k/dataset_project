#include "common.hpp"

namespace engine {
using namespace std;

namespace {

const int kMaxLine = 2048;
const i64 kMetricHigh = 1000000;
const i64 kCallsHigh = 100000;

bool parse_i64(const string &text, i64 low, i64 high, i64 &out, string &error) {
    bool negative = text.size() > 0 && text[0] == '-';
    string digits = negative ? text.substr(1) : text;
    if (digits.empty()) {
        error = "ARG";
        return false;
    }
    for (char ch : digits) {
        if (!isdigit(static_cast<unsigned char>(ch))) {
            error = "ARG";
            return false;
        }
    }
    if (digits.size() > 9) {
        error = "RANGE";
        return false;
    }
    i64 value = 0;
    for (char ch : digits) {
        value = value * 10 + (ch - '0');
    }
    if (negative) value = -value;
    if (value < low || value > high) {
        error = "RANGE";
        return false;
    }
    out = value;
    return true;
}

bool parse_id(const string &text, string &out, string &error) {
    if (text.empty() || text.size() > 16) {
        error = "ARG";
        return false;
    }
    for (char ch : text) {
        if (!isalnum(static_cast<unsigned char>(ch)) && ch != '_' && ch != '-') {
            error = "ARG";
            return false;
        }
    }
    out = text;
    return true;
}

bool validate_keys(const map<string, string> &fields,
                   const vector<string> &required,
                   const vector<string> &optional,
                   string &error) {
    for (const string &key : required) {
        if (fields.find(key) == fields.end()) {
            error = "SYNTAX";
            return false;
        }
    }
    for (const auto &pair : fields) {
        bool allowed = false;
        for (const string &key : required) allowed = allowed || pair.first == key;
        for (const string &key : optional) allowed = allowed || pair.first == key;
        if (!allowed) {
            error = "ARG";
            return false;
        }
    }
    return true;
}

bool decode_fields(const vector<string> &tokens, map<string, string> &fields, string &error) {
    if (tokens.empty()) {
        error = "SYNTAX";
        return false;
    }
    for (const string &token : tokens) {
        size_t split = token.find('=');
        if (split == string::npos || token.find('=', split + 1) != string::npos) {
            error = "SYNTAX";
            return false;
        }
        string key = token.substr(0, split);
        if (key.empty()) {
            error = "SYNTAX";
            return false;
        }
        if (fields.count(key) > 0) {
            error = "SYNTAX";
            return false;
        }
        fields[key] = token.substr(split + 1);
    }
    return true;
}

bool field_bounds(const string &field, i64 &high) {
    if (field == "cpu" || field == "mem" || field == "io") {
        high = kMetricHigh;
        return true;
    }
    if (field == "calls") {
        high = kCallsHigh;
        return true;
    }
    return false;
}

}  // namespace

ParseKind parse_request(const string &line, Request &request, string &error) {
    string text = line;
    if (!text.empty() && text.back() == '\r') text.pop_back();
    if (text.size() > static_cast<size_t>(kMaxLine)) {
        error = "SYNTAX";
        return ParseKind::Invalid;
    }
    size_t begin = 0;
    while (begin < text.size() && isspace(static_cast<unsigned char>(text[begin]))) ++begin;
    if (begin == text.size()) return ParseKind::Blank;
    vector<string> tokens;
    string token;
    istringstream stream(text);
    while (stream >> token) tokens.push_back(token);
    const string verb = tokens[0];
    if (verb == "EXIT" || verb == "QUIT") {
        if (tokens.size() != 1) {
            error = "SYNTAX";
            return ParseKind::Invalid;
        }
        request.verb = verb == "EXIT" ? Verb::Exit : Verb::Quit;
        return ParseKind::Valid;
    }
    if (verb != "REGISTER" && verb != "UPDATE" && verb != "REMOVE" &&
        verb != "ROLLBACK" && verb != "FILTER" && verb != "LEADERBOARD" &&
        verb != "REPORT") {
        error = "UNKNOWN";
        return ParseKind::Invalid;
    }
    vector<string> rest(tokens.begin() + 1, tokens.end());
    if (verb == "REPORT" && rest.empty()) {
        request.verb = Verb::Report;
        request.has_id = false;
        return ParseKind::Valid;
    }
    if (verb == "ROLLBACK" && rest.empty()) {
        request.verb = Verb::Rollback;
        request.steps = 1;
        return ParseKind::Valid;
    }
    map<string, string> fields;
    if (!decode_fields(rest, fields, error)) return ParseKind::Invalid;
    if (verb == "REGISTER") {
        if (!validate_keys(fields, {"id", "cpu", "mem", "io", "calls"}, {}, error)) return ParseKind::Invalid;
        request.verb = Verb::Register;
        if (!parse_id(fields["id"], request.id, error)) return ParseKind::Invalid;
        if (!parse_i64(fields["cpu"], 0, kMetricHigh, request.cpu, error)) return ParseKind::Invalid;
        if (!parse_i64(fields["mem"], 0, kMetricHigh, request.mem, error)) return ParseKind::Invalid;
        if (!parse_i64(fields["io"], 0, kMetricHigh, request.io, error)) return ParseKind::Invalid;
        if (!parse_i64(fields["calls"], 1, kCallsHigh, request.calls, error)) return ParseKind::Invalid;
        return ParseKind::Valid;
    }
    if (verb == "UPDATE") {
        if (!validate_keys(fields, {"id", "field", "value"}, {}, error)) return ParseKind::Invalid;
        request.verb = Verb::Update;
        request.field = fields["field"];
        i64 high = 0;
        if (!field_bounds(request.field, high)) {
            error = "ARG";
            return ParseKind::Invalid;
        }
        if (!parse_id(fields["id"], request.id, error)) return ParseKind::Invalid;
        if (!parse_i64(fields["value"], request.field == "calls" ? 1 : 0,
                       high, request.value, error)) return ParseKind::Invalid;
        return ParseKind::Valid;
    }
    if (verb == "REMOVE") {
        if (!validate_keys(fields, {"id"}, {}, error)) return ParseKind::Invalid;
        request.verb = Verb::Remove;
        if (!parse_id(fields["id"], request.id, error)) return ParseKind::Invalid;
        return ParseKind::Valid;
    }
    if (verb == "ROLLBACK") {
        if (!validate_keys(fields, {}, {"steps"}, error)) return ParseKind::Invalid;
        request.verb = Verb::Rollback;
        request.steps = 1;
        if (fields.count("steps") > 0 &&
            !parse_i64(fields["steps"], 1, 1000, request.steps, error)) return ParseKind::Invalid;
        return ParseKind::Valid;
    }
    if (verb == "FILTER") {
        if (!validate_keys(fields, {"field", "min", "max"}, {"sort", "top"}, error)) return ParseKind::Invalid;
        request.verb = Verb::Filter;
        request.field = fields["field"];
        i64 field_high = 0;
        if (!field_bounds(request.field, field_high)) {
            error = "ARG";
            return ParseKind::Invalid;
        }
        request.sort = fields.count("sort") > 0 ? fields["sort"] : "id";
        i64 sort_high = 0;
        if (request.sort != "id" && !field_bounds(request.sort, sort_high)) {
            error = "ARG";
            return ParseKind::Invalid;
        }
        if (!parse_i64(fields["min"], 0, field_high, request.minv, error)) return ParseKind::Invalid;
        if (!parse_i64(fields["max"], 0, field_high, request.maxv, error)) return ParseKind::Invalid;
        if (request.minv > request.maxv) {
            error = "RANGE";
            return ParseKind::Invalid;
        }
        if (fields.count("top") > 0 &&
            !parse_i64(fields["top"], 1, 100, request.top, error)) return ParseKind::Invalid;
        return ParseKind::Valid;
    }
    if (verb == "LEADERBOARD") {
        if (!validate_keys(fields, {"metric", "top"}, {}, error)) return ParseKind::Invalid;
        request.verb = Verb::Leaderboard;
        request.metric = fields["metric"];
        if (request.metric != "total" && !field_bounds(request.metric, request.value)) {
            error = "ARG";
            return ParseKind::Invalid;
        }
        if (!parse_i64(fields["top"], 1, 100, request.top, error)) return ParseKind::Invalid;
        return ParseKind::Valid;
    }
    if (!validate_keys(fields, {}, {"id"}, error)) return ParseKind::Invalid;
    request.verb = Verb::Report;
    request.has_id = fields.count("id") > 0;
    if (request.has_id && !parse_id(fields["id"], request.id, error)) return ParseKind::Invalid;
    return ParseKind::Valid;
}

}  // namespace engine
