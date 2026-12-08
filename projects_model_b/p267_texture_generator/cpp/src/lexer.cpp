#include "common.hpp"

namespace engine {

using namespace std;

namespace {

const map<string, vector<string>> &command_keys() {
    static const map<string, vector<string>> table = {
        {"DEFINE", {"id", "seed", "scale", "octaves", "contrast", "blend", "tiling"}},
        {"UPDATE", {"id", "seed", "scale", "octaves", "contrast", "blend", "tiling"}},
        {"REMOVE", {"id"}},
        {"FILTER", {"blend", "tiling", "min_contrast", "max_contrast", "sort", "order", "limit"}},
        {"LEADERBOARD", {"key", "top"}},
        {"REPORT", {"id", "mode"}},
        {"ROLLBACK", {"steps"}},
    };
    return table;
}

const map<string, pair<i64, i64>> &bounds_table() {
    static const map<string, pair<i64, i64>> table = {
        {"seed", {0, 65535}}, {"scale", {1, 64}}, {"octaves", {1, 8}},
        {"contrast", {0, 100}}, {"min_contrast", {0, 100}}, {"max_contrast", {0, 100}},
        {"limit", {1, 500}}, {"top", {1, 50}}, {"steps", {1, 50}},
    };
    return table;
}

const map<string, vector<string>> &mode_table() {
    static const map<string, vector<string>> table = {
        {"blend", {"NORMAL", "ADD", "MULTIPLY", "OVERLAY"}},
        {"tiling", {"CLAMP", "SEAMLESS"}},
        {"order", {"ASC", "DESC"}},
        {"sort", {"ID", "CONTRAST", "SCALE", "SEED", "OCTAVES"}},
        {"key", {"CONTRAST", "SCALE", "OCTAVES", "SEED"}},
        {"mode", {"ALL"}},
    };
    return table;
}

}  // namespace

vector<string> tokenize(const string &line) {
    vector<string> out;
    size_t index = 0;
    while (index < line.size() && out.size() < static_cast<size_t>(kMaxTokens)) {
        while (index < line.size() && isspace(static_cast<unsigned char>(line[index])) != 0) {
            index += 1;
        }
        size_t start = index;
        while (index < line.size() && isspace(static_cast<unsigned char>(line[index])) == 0) {
            index += 1;
        }
        if (index > start) {
            out.push_back(line.substr(start, index - start));
        }
    }
    return out;
}

bool is_ident(const string &tok) {
    if (tok.empty() || tok.size() > 24) {
        return false;
    }
    if (tok[0] < 'a' || tok[0] > 'z') {
        return false;
    }
    for (char ch : tok) {
        bool lower = ch >= 'a' && ch <= 'z';
        bool digit = ch >= '0' && ch <= '9';
        if (!lower && !digit && ch != '_') {
            return false;
        }
    }
    return true;
}

bool to_int(const string &text, i64 &out) {
    if (text.empty() || text.size() > 13) {
        return false;
    }
    size_t start = 0;
    bool negative = false;
    if (text[0] == '-') {
        negative = true;
        start = 1;
    }
    if (start >= text.size() || text.size() - start > 12) {
        return false;
    }
    i64 value = 0;
    for (size_t i = start; i < text.size(); i += 1) {
        char ch = text[i];
        if (ch < '0' || ch > '9') {
            return false;
        }
        value = value * 10 + static_cast<i64>(ch - '0');
    }
    out = negative ? -value : value;
    return true;
}

Status parse_pairs(const vector<string> &tokens, map<string, string> &out) {
    out.clear();
    for (const string &tok : tokens) {
        size_t split = tok.find('=');
        if (split == string::npos || split == 0 || split + 1 >= tok.size()) {
            return Status::Syntax;
        }
        string key = tok.substr(0, split);
        string value = tok.substr(split + 1);
        if (value.find('=') != string::npos) {
            return Status::Syntax;
        }
        for (char ch : key) {
            bool lower = ch >= 'a' && ch <= 'z';
            if (!lower && ch != '_') {
                return Status::Syntax;
            }
        }
        if (out.find(key) != out.end()) {
            return Status::BadArg;
        }
        out[key] = value;
    }
    return Status::Ok;
}

Status check_keys(const string &cmd, const map<string, string> &pairs) {
    const map<string, vector<string>> &table = command_keys();
    auto entry = table.find(cmd);
    if (entry == table.end()) {
        return Status::Syntax;
    }
    const vector<string> &allowed = entry->second;
    for (const auto &pair : pairs) {
        if (find(allowed.begin(), allowed.end(), pair.first) == allowed.end()) {
            return Status::Syntax;
        }
    }
    return Status::Ok;
}

bool in_bounds(const string &name, i64 value) {
    const map<string, pair<i64, i64>> &table = bounds_table();
    auto entry = table.find(name);
    if (entry == table.end()) {
        return false;
    }
    return value >= entry->second.first && value <= entry->second.second;
}

Status decode_int(const string &name, const string &raw, i64 &out) {
    i64 value = 0;
    if (!to_int(raw, value)) {
        return Status::BadArg;
    }
    if (!in_bounds(name, value)) {
        return Status::Bounds;
    }
    out = value;
    return Status::Ok;
}

string lower_ascii(const string &s) {
    string out = s;
    for (char &ch : out) {
        if (ch >= 'A' && ch <= 'Z') {
            ch = static_cast<char>(ch - 'A' + 'a');
        }
    }
    return out;
}

Status decode_mode(const string &name, const string &raw, string &out) {
    const map<string, vector<string>> &table = mode_table();
    auto entry = table.find(name);
    if (entry == table.end()) {
        return Status::BadArg;
    }
    string upper = raw;
    for (char &ch : upper) {
        if (ch >= 'a' && ch <= 'z') {
            ch = static_cast<char>(ch - 'a' + 'A');
        }
    }
    const vector<string> &choices = entry->second;
    if (find(choices.begin(), choices.end(), upper) == choices.end()) {
        return Status::BadArg;
    }
    out = upper;
    return Status::Ok;
}

}  // namespace engine
