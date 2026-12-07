#include "common.hpp"

using namespace std;
using namespace engine;

namespace {

bool ascii_identifier(const string &value) {
    if (value.empty() || value.size() > 24) {
        return false;
    }
    for (char character : value) {
        const bool digit = character >= '0' && character <= '9';
        const bool upper = character >= 'A' && character <= 'Z';
        const bool lower = character >= 'a' && character <= 'z';
        if (!(digit || upper || lower || character == '-' || character == '_')) {
            return false;
        }
    }
    return true;
}

string upper_copy(string value) {
    for (char &character : value) {
        character = static_cast<char>(toupper(character));
    }
    return value;
}

}  // namespace

Status engine::lex_require_id(const string &raw, string &value, string &error) {
    if (!ascii_identifier(raw)) {
        return fail(Status::BadArg, error, "ERR ARG");
    }
    value = raw;
    return Status::Ok;
}

Status engine::lex_decode_int(const string &raw, i64 low, i64 high, i64 &value,
                              string &error) {
    size_t start = !raw.empty() && raw[0] == '-' ? 1U : 0U;
    if (raw.size() == start) {
        return fail(Status::BadArg, error, "ERR ARG");
    }
    for (size_t index = start; index < raw.size(); ++index) {
        if (raw[index] < '0' || raw[index] > '9') {
            return fail(Status::BadArg, error, "ERR ARG");
        }
    }
    i64 parsed = 0;
    try {
        parsed = stoll(raw);
    } catch (const exception &) {
        return fail(Status::Bounds, error, "ERR BOUNDS");
    }
    if (parsed < low || parsed > high) {
        return fail(Status::Bounds, error, "ERR BOUNDS");
    }
    value = parsed;
    return Status::Ok;
}

Status engine::lex_decode_list(const string &raw, size_t low_count,
                               size_t high_count, vector<string> &values,
                               string &error) {
    values.clear();
    string current;
    for (char character : raw) {
        if (character == ',') {
            values.push_back(current);
            current.clear();
        } else {
            current.push_back(character);
        }
    }
    values.push_back(current);
    for (const string &part : values) {
        if (!ascii_identifier(part)) {
            return fail(Status::BadArg, error, "ERR ARG");
        }
    }
    if (values.size() < low_count || values.size() > high_count) {
        return fail(Status::PartySize, error, "ERR PARTY_SIZE");
    }
    set<string> seen(values.begin(), values.end());
    if (seen.size() != values.size()) {
        return fail(Status::MemberDup, error, "ERR MEMBER_DUP");
    }
    return Status::Ok;
}

Status engine::lex_parse_line(const string &line, string &command,
                              ArgMap &args, string &error) {
    args.clear();
    istringstream stream(line);
    string token;
    if (!(stream >> token)) {
        return Status::Ok;
    }
    command = upper_copy(token);
    while (stream >> token) {
        const size_t first = token.find('=');
        if (first == string::npos || token.find('=', first + 1) != string::npos) {
            return fail(Status::Syntax, error, "ERR SYNTAX");
        }
        const string key = token.substr(0, first);
        const string value = token.substr(first + 1);
        if (key.empty() || value.empty() || args.count(key) != 0) {
            return fail(Status::Syntax, error, "ERR SYNTAX");
        }
        args[key] = value;
    }
    return Status::Ok;
}
