#include "common.hpp"

using namespace std;
using namespace engine;

namespace {

string upper_copy(const string &text) {
    string output = text;
    for (size_t index = 0; index < output.size(); ++index) {
        output[index] = static_cast<char>(toupper(static_cast<unsigned char>(output[index])));
    }
    return output;
}

string lower_copy(const string &text) {
    string output = text;
    for (size_t index = 0; index < output.size(); ++index) {
        output[index] = static_cast<char>(tolower(static_cast<unsigned char>(output[index])));
    }
    return output;
}

}  // namespace

std::vector<std::string> engine::fail(const std::string &code) {
    return vector<string>{string("ERR ") + code};
}

bool engine::decode_int(const std::string &text, i64 &out) {
    if (text.empty()) {
        return false;
    }
    size_t pos = 0;
    bool negative = false;
    if (text[0] == '-') {
        negative = true;
        pos = 1;
    }
    if (pos >= text.size()) {
        return false;
    }
    for (size_t index = pos; index < text.size(); ++index) {
        if (text[index] < '0' || text[index] > '9') {
            return false;
        }
    }
    i64 value = 0;
    for (size_t index = pos; index < text.size(); ++index) {
        value = value * 10 + static_cast<i64>(text[index] - '0');
        if (value > 1000000) {
            value = 1000000;
            break;
        }
    }
    out = negative ? -value : value;
    return true;
}

bool engine::valid_id(const std::string &text) {
    if (text.empty() || text.size() > 12) {
        return false;
    }
    for (size_t index = 0; index < text.size(); ++index) {
        char symbol = text[index];
        bool letter = (symbol >= 'a' && symbol <= 'z') || (symbol >= 'A' && symbol <= 'Z');
        bool digit = symbol >= '0' && symbol <= '9';
        if (!letter && !digit && symbol != '_') {
            return false;
        }
    }
    return true;
}

bool engine::has_arg(const ArgMap &args, const std::string &key) {
    return args.find(key) != args.end();
}

const std::string *engine::find_arg(const ArgMap &args, const std::string &key) {
    auto it = args.find(key);
    if (it == args.end()) {
        return nullptr;
    }
    return &it->second;
}

bool engine::reject_unknown(const ArgMap &args, const std::vector<std::string> &allowed) {
    for (const auto &entry : args) {
        bool known = false;
        for (const string &key : allowed) {
            if (entry.first == key) {
                known = true;
                break;
            }
        }
        if (!known) {
            return true;
        }
    }
    return false;
}

LexResult engine::lex_line(const std::string &line) {
    LexResult result;
    istringstream stream(line);
    string token;
    if (!(stream >> token)) {
        return result;
    }
    result.cmd = upper_copy(token);
    while (stream >> token) {
        size_t pos = token.find('=');
        if (pos == string::npos || token.find('=', pos + 1) != string::npos) {
            result.bad = true;
            return result;
        }
        string key = lower_copy(token.substr(0, pos));
        string value = token.substr(pos + 1);
        if (key.empty() || value.empty() || result.args.count(key) > 0) {
            result.bad = true;
            return result;
        }
        result.args[key] = value;
    }
    return result;
}
