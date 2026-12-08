#include "common.hpp"

using namespace std;
using namespace engine;

namespace engine {

bool has_key(const Args& args, const string& key) {
    return args.find(key) != args.end();
}

Decoded split_line(const string& line) {
    Decoded decoded;
    istringstream stream(line);
    string part;
    bool first = true;
    while (stream >> part) {
        if (first) {
            decoded.command = part;
            for (char& ch : decoded.command) {
                ch = static_cast<char>(toupper(static_cast<unsigned char>(ch)));
            }
            for (char ch : decoded.command) {
                if (!isalpha(static_cast<unsigned char>(ch))) {
                    throw Fault{"SYNTAX"};
                }
            }
            first = false;
            continue;
        }
        size_t cut = part.find('=');
        if (cut == string::npos || cut == 0 || cut + 1 == part.size()) {
            throw Fault{"SYNTAX"};
        }
        Token token{part.substr(0, cut), part.substr(cut + 1)};
        if (!isalpha(static_cast<unsigned char>(token.key[0]))) {
            throw Fault{"SYNTAX"};
        }
        for (char ch : token.key) {
            if (!isalnum(static_cast<unsigned char>(ch)) && ch != '_') {
                throw Fault{"SYNTAX"};
            }
        }
        for (char& ch : token.key) {
            ch = static_cast<char>(tolower(static_cast<unsigned char>(ch)));
        }
        decoded.fields.push_back(token);
    }
    return decoded;
}

Args decode_fields(const vector<Token>& fields) {
    Args args;
    for (const Token& token : fields) {
        if (args.find(token.key) != args.end()) {
            throw Fault{"SYNTAX"};
        }
        args.emplace(token.key, token.value);
    }
    return args;
}

i64 parse_int(const Args& args, const string& key, bool required,
              i64 fallback, i64 low, i64 high) {
    auto found = args.find(key);
    if (found == args.end()) {
        if (required) throw Fault{"SYNTAX"};
        return fallback;
    }
    const string& text = found->second;
    if (text.empty()) throw Fault{"SYNTAX"};
    i64 value = 0;
    for (char ch : text) {
        if (!isdigit(static_cast<unsigned char>(ch))) throw Fault{"SYNTAX"};
        int digit = ch - '0';
        if (value > 900000000000000LL) throw Fault{"ARG"};
        value = value * 10 + digit;
    }
    if (value < low || value > high) throw Fault{"ARG"};
    return value;
}

string parse_id(const Args& args) {
    auto found = args.find("id");
    if (found == args.end()) throw Fault{"SYNTAX"};
    const string& value = found->second;
    if (value.empty() || !isalpha(static_cast<unsigned char>(value[0])) ||
        value.size() > 24) {
        throw Fault{value.size() > 24 ? "ARG" : "SYNTAX"};
    }
    for (char ch : value) {
        if (!isalnum(static_cast<unsigned char>(ch)) && ch != '_') {
            throw Fault{"SYNTAX"};
        }
    }
    if (value.find("__") != string::npos) throw Fault{"SYNTAX"};
    return value;
}

Pitch decode_pitch(const string& text) {
    if (text.size() < 2 || text.size() > 3) throw Fault{"ARG"};
    char letter = static_cast<char>(toupper(static_cast<unsigned char>(text[0])));
    if (letter < 'A' || letter > 'G') throw Fault{"ARG"};
    bool sharp = text.size() == 3;
    if (sharp && text[1] != '#') throw Fault{"ARG"};
    char octave_char = text[text.size() - 1];
    if (!isdigit(static_cast<unsigned char>(octave_char))) throw Fault{"ARG"};
    int octave = octave_char - '0';
    static const int base[7] = {9, 11, 0, 2, 4, 5, 7};
    int pitch_class = base[letter - 'A'] + (sharp ? 1 : 0);
    int midi = (octave + 1) * 12 + pitch_class;
    string canonical;
    canonical.push_back(letter);
    if (sharp) canonical.push_back('#');
    canonical.push_back(octave_char);
    return Pitch{midi, canonical};
}

}  // namespace engine
