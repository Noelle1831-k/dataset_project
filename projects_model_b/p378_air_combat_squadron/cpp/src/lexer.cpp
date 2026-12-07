#include "../src/common.hpp"
using namespace std;
namespace engine {

vector<string> splitLine(const std::string& line) {
    vector<string> tokens;
    size_t index = 0;
    while (index < line.size()) {
        while (index < line.size() && isspace(static_cast<unsigned char>(line[index]))) index++;
        size_t start = index;
        while (index < line.size() && !isspace(static_cast<unsigned char>(line[index]))) index++;
        if (start < index) tokens.push_back(line.substr(start, index - start));
    }
    return tokens;
}

bool parseInteger(const std::string& token, i64 low, i64 high, i64& out) {
    if (token.empty() || token[0] == '+') return false;
    size_t start = token[0] == '-' ? 1 : 0;
    if (start == token.size()) return false;
    for (size_t index = start; index < token.size(); index++) {
        if (!isdigit(static_cast<unsigned char>(token[index]))) return false;
    }
    try {
        out = stoll(token);
    } catch (...) {
        return false;
    }
    return out >= low && out <= high;
}

bool parseIdent(const std::string& token, std::string& out) {
    if (token.size() < 1 || token.size() > 8) return false;
    for (char ch : token) {
        if (!isalnum(static_cast<unsigned char>(ch)) && ch != '_' && ch != '-') return false;
    }
    out = token;
    for (char& ch : out) ch = static_cast<char>(toupper(static_cast<unsigned char>(ch)));
    return true;
}

bool parseRole(const std::string& token, std::string& out) {
    out = token;
    for (char& ch : out) ch = static_cast<char>(toupper(static_cast<unsigned char>(ch)));
    return out == "FIGHTER" || out == "INTERCEPTOR" || out == "BOMBER";
}

bool parseStatus(const std::string& token, std::string& out) {
    out = token;
    for (char& ch : out) ch = static_cast<char>(toupper(static_cast<unsigned char>(ch)));
    return out == "ACTIVE" || out == "DAMAGED" || out == "DOWN";
}

bool parseFilter(const vector<string>& tokens, Filter& out) {
    out = Filter{};
    for (const string& token : tokens) {
        size_t mark = token.find('=');
        if (mark == string::npos || token.find('=', mark + 1) != string::npos) return false;
        string key = token.substr(0, mark);
        string value = token.substr(mark + 1);
        if (key == "role" && !out.role.has_value()) {
            string decoded;
            if (!parseRole(value, decoded)) return false;
            out.role = decoded;
        } else if (key == "status" && !out.status.has_value()) {
            string decoded;
            if (!parseStatus(value, decoded)) return false;
            out.status = decoded;
        } else if (key == "min_score" && !out.min_score.has_value()) {
            i64 decoded = 0;
            if (!parseInteger(value, 0, 1000000000LL, decoded)) return false;
            out.min_score = decoded;
        } else {
            return false;
        }
    }
    return out.role.has_value() || out.status.has_value() || out.min_score.has_value();
}
}
