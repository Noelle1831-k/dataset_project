#include "common.hpp"

using namespace std;

namespace engine {

string lower_text(const string &value) {
    string result = value;
    for (char &character : result) {
        character = static_cast<char>(tolower(static_cast<unsigned char>(character)));
    }
    return result;
}

vector<string> tokenize(const string &line) {
    vector<string> tokens;
    istringstream stream(line);
    string token;
    while (stream >> token) {
        tokens.push_back(token);
    }
    return tokens;
}

string read_command(const vector<string> &tokens) {
    if (tokens.empty()) throw ParseError(Status::Syntax);
    string command = lower_text(tokens[0]);
    for (char character : command) {
        if (!isalpha(static_cast<unsigned char>(character))) {
            throw ParseError(Status::Syntax);
        }
    }
    return command;
}

Pairs read_pairs(const vector<string> &tokens) {
    Pairs pairs;
    for (size_t index = 1; index < tokens.size(); ++index) {
        const string &token = tokens[index];
        if (count(token.begin(), token.end(), '=') != 1) {
            throw ParseError(Status::Syntax);
        }
        size_t at = token.find('=');
        string key = lower_text(token.substr(0, at));
        if (key.empty() || pairs.count(key) != 0) throw ParseError(Status::Syntax);
        for (char character : key) {
            if (!isalnum(static_cast<unsigned char>(character)) && character != '_') {
                throw ParseError(Status::Syntax);
            }
        }
        pairs[key] = lower_text(token.substr(at + 1));
    }
    return pairs;
}

i64 decode_int(const string &value, i64 low, i64 high) {
    if (value.empty() || value.size() > 9) throw ParseError(Status::BadArg);
    for (char character : value) {
        if (!isdigit(static_cast<unsigned char>(character))) {
            throw ParseError(Status::BadArg);
        }
    }
    i64 number = 0;
    for (char character : value) {
        number = number * 10 + static_cast<i64>(character - '0');
    }
    if (number < low || number > high) throw ParseError(Status::BadArg);
    return number;
}

string decode_token(const string &value, size_t maximum) {
    if (value.empty() || value.size() > maximum) throw ParseError(Status::BadArg);
    for (char character : value) {
        if (!isalnum(static_cast<unsigned char>(character)) &&
            character != '_' && character != '-') {
            throw ParseError(Status::BadArg);
        }
    }
    return value;
}

string error_text(Status status) {
    if (status == Status::Syntax) return "SYNTAX";
    if (status == Status::BadArg) return "ARG";
    if (status == Status::NotFound) return "NOT_FOUND";
    if (status == Status::Conflict) return "CONFLICT";
    return "ARG";
}

} // namespace engine
