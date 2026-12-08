#include "common.hpp"
using namespace std;
using namespace engine;

namespace engine {

vector<string> tokenize(const string &line) {
    string cleaned = line;
    while (!cleaned.empty() && isspace(static_cast<unsigned char>(cleaned.back()))) {
        cleaned.pop_back();
    }
    size_t first = 0;
    while (first < cleaned.size() && isspace(static_cast<unsigned char>(cleaned[first]))) {
        first += 1;
    }
    if (first == cleaned.size()) return {};
    cleaned = cleaned.substr(first);
    istringstream stream(cleaned);
    vector<string> tokens;
    string part;
    while (stream >> part) {
        string upper;
        upper.reserve(part.size());
        for (char ch : part) upper.push_back(static_cast<char>(toupper(ch)));
        tokens.push_back(upper);
    }
    return tokens;
}

i64 decodeInt(const string &text) {
    if (text.empty()) throw ProtocolError("ERR ARGS");
    size_t index = 0;
    bool negative = false;
    if (text[0] == '+' || text[0] == '-') {
        negative = text[0] == '-';
        index = 1;
    }
    if (index == text.size()) throw ProtocolError("ERR ARGS");
    i64 value = 0;
    while (index < text.size()) {
        char ch = text[index];
        if (!isdigit(static_cast<unsigned char>(ch))) throw ProtocolError("ERR ARGS");
        if (value > (numeric_limits<i64>::max() - (ch - '0')) / 10) {
            throw ProtocolError("ERR ARGS");
        }
        value = value * 10 + (ch - '0');
        index += 1;
    }
    return negative ? -value : value;
}

i64 requireRange(i64 value, i64 low, i64 high) {
    if (value < low || value > high) throw ProtocolError("ERR BOUNDS");
    return value;
}

vector<i64> parseExact(const vector<string> &tokens, size_t count, i64 low, i64 high) {
    if (tokens.size() != count + 1) throw ProtocolError("ERR ARGS");
    vector<i64> values;
    values.reserve(count);
    for (size_t index = 1; index <= count; index += 1) {
        values.push_back(requireRange(decodeInt(tokens[index]), low, high));
    }
    return values;
}

QueryArgs parseQueryArgs(const vector<string> &tokens) {
    if (tokens.size() < 2) throw ProtocolError("ERR ARGS");
    QueryArgs args;
    args.mode = tokens[1];
    if (args.mode == "FILTER" && tokens.size() == 3) {
        args.first = decodeInt(tokens[2]);
    } else if (args.mode == "CELL" && tokens.size() == 4) {
        args.first = decodeInt(tokens[2]);
        args.second = decodeInt(tokens[3]);
    } else if (args.mode == "RANK" && tokens.size() == 3) {
        args.first = decodeInt(tokens[2]);
    } else {
        throw ProtocolError("ERR ARGS");
    }
    return args;
}

}  // namespace engine
