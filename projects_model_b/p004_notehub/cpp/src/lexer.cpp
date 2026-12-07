#include "common.hpp"

using namespace std;
using namespace engine;

string engine::statusCode(Status status) {
    switch (status) {
    case Status::Syntax: return "SYNTAX";
    case Status::BadArg: return "ARG";
    case Status::NotFound: return "NOT_FOUND";
    case Status::Range: return "RANGE";
    case Status::State: return "STATE";
    case Status::Empty: return "EMPTY";
    case Status::Unknown: return "UNKNOWN";
    default: return "OK";
    }
}

Reply engine::successReply(vector<string> lines) {
    Reply reply;
    reply.ok = true;
    reply.status = Status::Ok;
    reply.lines = std::move(lines);
    return reply;
}

Reply engine::failureReply(Status status) {
    Reply reply;
    reply.ok = false;
    reply.status = status;
    return reply;
}

bool engine::decodeInt(const std::string &raw, i64 &value) {
    if (raw.empty()) return false;
    size_t index = 0;
    bool negative = raw[0] == '-';
    if (negative) index = 1;
    if (index >= raw.size()) return false;
    i64 parsed = 0;
    for (; index < raw.size(); ++index) {
        char ch = raw[index];
        if (ch < '0' || ch > '9') return false;
        i64 digit = static_cast<i64>(ch - '0');
        if (parsed > (MAX_SAFE_INTEGER - digit) / 10) return false;
        parsed = parsed * 10 + digit;
    }
    value = negative ? -parsed : parsed;
    return true;
}

bool engine::parseLine(const string &line, Request &request, Status &status) {
    size_t first = 0;
    while (first < line.size() && isspace(static_cast<unsigned char>(line[first])) != 0) first++;
    size_t last = line.size();
    while (last > first && isspace(static_cast<unsigned char>(line[last - 1])) != 0) last--;
    if (first == last || last - first > MAX_LINE) {
        status = Status::Syntax;
        return false;
    }
    string clean = line.substr(first, last - first);
    istringstream stream(clean);
    vector<string> tokens;
    string token;
    while (stream >> token) tokens.push_back(token);
    if (tokens.size() - 1 > MAX_FIELDS) {
        status = Status::BadArg;
        return false;
    }
    request.command = tokens[0];
    request.fields.clear();
    for (size_t i = 1; i < tokens.size(); ++i) {
        size_t equals = tokens[i].find('=');
        if (equals == string::npos || tokens[i].find('=', equals + 1) != string::npos) {
            status = Status::Syntax;
            return false;
        }
        string key = tokens[i].substr(0, equals);
        string value = tokens[i].substr(equals + 1);
        if (key.empty() || value.empty() || request.fields.count(key) != 0) {
            status = Status::BadArg;
            return false;
        }
        request.fields[key] = value;
    }
    return true;
}

bool engine::checkKeys(const Request &request, const set<string> &allowed) {
    for (const auto &entry : request.fields) {
        if (allowed.count(entry.first) == 0) return false;
    }
    return true;
}

bool engine::intField(const Request &request, const string &name, i64 minimum,
                      i64 maximum, bool required, i64 fallback, i64 &value,
                      Status &status) {
    auto found = request.fields.find(name);
    if (found == request.fields.end()) {
        if (required) {
            status = Status::BadArg;
            return false;
        }
        value = fallback;
        return true;
    }
    if (!decodeInt(found->second, value)) {
        status = Status::BadArg;
        return false;
    }
    if (value < minimum || value > maximum) {
        status = Status::Range;
        return false;
    }
    return true;
}

bool engine::textField(const Request &request, const string &name, bool required,
                       const string &fallback, string &value, Status &status) {
    auto found = request.fields.find(name);
    if (found == request.fields.end()) {
        if (required) {
            status = Status::BadArg;
            return false;
        }
        value = fallback;
        return true;
    }
    if (!isText(found->second)) {
        status = Status::BadArg;
        return false;
    }
    value = found->second;
    return true;
}
