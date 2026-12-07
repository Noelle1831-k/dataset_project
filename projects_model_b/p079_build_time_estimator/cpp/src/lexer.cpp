#include "common.hpp"

#include <sstream>

using namespace std;

namespace engine {

namespace {

bool allowed_build_field(const string &key) {
    return key == "modules" || key == "loc" ||
           key == "complexity" || key == "team";
}

bool only_digits(const string &text) {
    if (text.empty()) {
        return false;
    }
    for (char ch : text) {
        if (ch < '0' || ch > '9') {
            return false;
        }
    }
    return true;
}

}  // namespace

Status lex_split(const string &line, vector<string> &tokens) {
    tokens.clear();
    istringstream stream(line);
    string token;
    while (stream >> token) {
        tokens.push_back(token);
    }
    return Status::Ok;
}

Status lex_decode_id(const string &raw, string &ident) {
    if (raw.empty() || raw.size() > 32) {
        return Status::InvalidId;
    }
    if (!isalpha(static_cast<unsigned char>(raw[0]))) {
        return Status::InvalidId;
    }
    for (char ch : raw) {
        if (!isalnum(static_cast<unsigned char>(ch)) && ch != '_' && ch != '-') {
            return Status::InvalidId;
        }
    }
    ident = raw;
    return Status::Ok;
}

Status lex_decode_uint(const string &raw, i64 &value) {
    if (!only_digits(raw)) {
        return Status::BadValue;
    }
    value = stoll(raw);
    return Status::Ok;
}

Status lex_decode_assignments(const vector<string> &tokens, Fields &fields) {
    fields.values.clear();
    for (const string &token : tokens) {
        const size_t equal = token.find('=');
        if (equal == string::npos || equal == 0 || equal + 1 >= token.size() ||
            token.find('=', equal + 1) != string::npos) {
            return Status::BadSyntax;
        }
        string key = token.substr(0, equal);
        for (char &ch : key) {
            ch = static_cast<char>(tolower(static_cast<unsigned char>(ch)));
        }
        if (fields.values.count(key) != 0) {
            return Status::DuplicateField;
        }
        fields.values[key] = token.substr(equal + 1);
    }
    return Status::Ok;
}

Status lex_validate_build(Fields &fields, bool require_all) {
    for (const auto &entry : fields.values) {
        if (!allowed_build_field(entry.first)) {
            return Status::BadField;
        }
    }
    if (require_all) {
        for (const string &key : {"modules", "loc", "complexity", "team"}) {
            if (fields.values.count(key) == 0) {
                return Status::MissingField;
            }
        }
    }
    for (const auto &entry : fields.values) {
        i64 value = 0;
        Status status = lex_decode_uint(entry.second, value);
        if (status != Status::Ok) {
            return status;
        }
        if (entry.first == "modules" && (value < 1 || value > 100000)) {
            return Status::BadValue;
        }
        if (entry.first == "loc" && (value < 0 || value > 10000000)) {
            return Status::BadValue;
        }
        if (entry.first == "complexity" && (value < 1 || value > 1000)) {
            return Status::BadValue;
        }
        if (entry.first == "team" && (value < 1 || value > 100000)) {
            return Status::BadValue;
        }
    }
    return Status::Ok;
}

Status lex_validate_filter(Fields &fields) {
    for (const auto &entry : fields.values) {
        const string &key = entry.first;
        if (key != "status" && key != "min_total" && key != "max_total" &&
            key != "min_team" && key != "max_team") {
            return Status::BadField;
        }
    }
    if (fields.values.count("status") != 0) {
        string status = fields.values["status"];
        for (char &ch : status) {
            ch = static_cast<char>(toupper(static_cast<unsigned char>(ch)));
        }
        if (status != "FAST" && status != "NORMAL" && status != "SLOW") {
            return Status::BadValue;
        }
        fields.values["status"] = status;
    }
    for (const string &key : {"min_total", "max_total", "min_team", "max_team"}) {
        if (fields.values.count(key) != 0) {
            i64 ignored = 0;
            Status status = lex_decode_uint(fields.values[key], ignored);
            if (status != Status::Ok) {
                return status;
            }
        }
    }
    return Status::Ok;
}

}  // namespace engine
