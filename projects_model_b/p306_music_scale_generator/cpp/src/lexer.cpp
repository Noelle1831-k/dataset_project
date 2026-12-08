#include "common.hpp"
using namespace std;
using namespace engine;

engine::CommandError::CommandError(const string &error_code)
    : runtime_error(error_code), code(error_code) {}

bool engine::has_key(const Params &params, const string &key) {
    return params.find(key) != params.end();
}

CommandLine engine::tokenize(const string &line) {
    istringstream stream(line);
    vector<string> parts;
    string word;
    while (stream >> word) {
        parts.push_back(word);
    }
    if (parts.empty()) {
        throw CommandError("EMPTY");
    }
    Params params;
    string verb = parts[0];
    if (verb.find('=') != string::npos) {
        throw CommandError("SYNTAX");
    }
    for (char &ch : verb) {
        ch = static_cast<char>(toupper(static_cast<unsigned char>(ch)));
    }
    for (size_t index = 1; index < parts.size(); ++index) {
        size_t split = parts[index].find('=');
        if (split == string::npos) {
            throw CommandError("SYNTAX");
        }
        string key = parts[index].substr(0, split);
        string value = parts[index].substr(split + 1);
        for (char &ch : key) {
            ch = static_cast<char>(tolower(static_cast<unsigned char>(ch)));
        }
        if (key.empty() || value.empty() || has_key(params, key)) {
            throw CommandError("SYNTAX");
        }
        params[key] = value;
    }
    return {verb, params};
}

void engine::require_keys(const Params &params, const vector<string> &allowed,
                          const vector<string> &required) {
    for (const auto &entry : params) {
        if (find(allowed.begin(), allowed.end(), entry.first) == allowed.end()) {
            throw CommandError("ARG");
        }
    }
    for (const auto &key : required) {
        if (!has_key(params, key)) {
            throw CommandError("ARG");
        }
    }
}

string engine::text_arg(const Params &params, const string &key) {
    if (!has_key(params, key) || params.at(key).empty()) {
        throw CommandError("ARG");
    }
    return params.at(key);
}

string engine::lower_arg(const Params &params, const string &key) {
    string value = text_arg(params, key);
    for (char &ch : value) {
        if (static_cast<unsigned char>(ch) > 127) {
            throw CommandError("ARG");
        }
        ch = static_cast<char>(tolower(static_cast<unsigned char>(ch)));
    }
    return value;
}

string engine::id_arg(const Params &params, const string &key) {
    string value = text_arg(params, key);
    if (value.size() > 24) {
        throw CommandError("ARG");
    }
    for (char ch : value) {
        bool valid = (ch >= 'A' && ch <= 'Z') || (ch >= 'a' && ch <= 'z') ||
                     (ch >= '0' && ch <= '9') || ch == '_';
        if (!valid) {
            throw CommandError("ARG");
        }
    }
    return value;
}

int engine::int_arg(const Params &params, const string &key) {
    string token = text_arg(params, key);
    size_t start = token[0] == '-' ? 1 : 0;
    if (start == token.size()) {
        throw CommandError("ARG");
    }
    for (size_t index = start; index < token.size(); ++index) {
        if (token[index] < '0' || token[index] > '9') {
            throw CommandError("ARG");
        }
    }
    try {
        long long value = stoll(token);
        if (value < numeric_limits<int>::min() || value > numeric_limits<int>::max()) {
            throw CommandError("RANGE");
        }
        return static_cast<int>(value);
    } catch (const out_of_range &) {
        throw CommandError("RANGE");
    }
}

int engine::int_arg(const Params &params, const string &key, int fallback) {
    return has_key(params, key) ? int_arg(params, key) : fallback;
}

int engine::bounded_int(const Params &params, const string &key, int minimum, int maximum) {
    int value = int_arg(params, key);
    if (value < minimum || value > maximum) {
        throw CommandError("RANGE");
    }
    return value;
}

int engine::bounded_int(const Params &params, const string &key, int minimum, int maximum,
                        int fallback) {
    int value = int_arg(params, key, fallback);
    if (value < minimum || value > maximum) {
        throw CommandError("RANGE");
    }
    return value;
}
