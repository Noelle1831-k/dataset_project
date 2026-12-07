#include "common.hpp"
#include <sstream>
using namespace std;
namespace engine {
vector<string> Split(const string& line) {
    istringstream stream(line);
    vector<string> parts;
    string token;
    while (stream >> token) {
        parts.push_back(token);
    }
    return parts;
}
bool ParseUInt(const string& text, i64 low, i64 high, i64& value) {
    if (text.empty()) {
        return false;
    }
    i64 number = 0;
    for (char ch : text) {
        if (ch < '0' || ch > '9') {
            return false;
        }
        number = number * 10 + (ch - '0');
        if (number > high) {
            return false;
        }
    }
    if (number < low) {
        return false;
    }
    value = number;
    return true;
}
bool ValidName(const string& text, int limit) {
    if (text.empty() || static_cast<int>(text.size()) > limit) {
        return false;
    }
    for (unsigned char ch : text) {
        if (!(isalnum(ch) || ch == '_' || ch == '-')) {
            return false;
        }
    }
    return true;
}
string CommandName(const string& token) {
    string result = token;
    for (char& ch : result) {
        ch = static_cast<char>(toupper(static_cast<unsigned char>(ch)));
    }
    return result;
}
string NormalizeMetric(const string& text) {
    string lowered = text;
    for (char& ch : lowered) {
        ch = static_cast<char>(tolower(static_cast<unsigned char>(ch)));
    }
    if (lowered == "jaccard" || lowered == "cosine") {
        return lowered;
    }
    return "";
}
string StatusCode(Status status) {
    switch (status) {
        case Status::BadArg: return "BAD_ARG";
        case Status::NotFound: return "NOT_FOUND";
        case Status::Exists: return "EXISTS";
        case Status::Range: return "RANGE";
        case Status::Unknown: return "UNKNOWN";
        default: return "BAD_ARG";
    }
}
}
