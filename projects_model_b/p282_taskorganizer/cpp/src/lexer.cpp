#include "common.hpp"
using namespace std;
using namespace engine;

Line engine::lex_line(const string &text) {
    istringstream stream(text);
    vector<string> parts;
    string part;
    while (stream >> part) parts.push_back(part);
    if (parts.empty()) throw CliError("SYNTAX");
    Line line;
    line.command = parts[0];
    for (char &ch : line.command) ch = static_cast<char>(toupper(static_cast<unsigned char>(ch)));
    for (size_t index = 1; index < parts.size(); ++index) {
        size_t first = parts[index].find('=');
        if (first == string::npos || first == 0 || first + 1 >= parts[index].size()) throw CliError("SYNTAX");
        if (parts[index].find('=', first + 1) != string::npos) throw CliError("SYNTAX");
        string key = parts[index].substr(0, first);
        string value = parts[index].substr(first + 1);
        if (line.args.count(key) != 0) throw CliError("SYNTAX");
        line.args[key] = value;
    }
    return line;
}

int engine::lex_int(const string &value, int lo, int hi) {
    if (value.empty()) throw CliError("SYNTAX");
    size_t index = 0;
    if (value[0] == '+' || value[0] == '-') index = 1;
    if (index >= value.size()) throw CliError("SYNTAX");
    i64 number = 0;
    for (; index < value.size(); ++index) {
        if (!isdigit(static_cast<unsigned char>(value[index]))) throw CliError("SYNTAX");
        number = number * 10 + (value[index] - '0');
        if (number > 1000000) throw CliError("SYNTAX");
    }
    if (value[0] == '-') number = -number;
    if (number < lo || number > hi) throw CliError("SYNTAX");
    return static_cast<int>(number);
}

string engine::lex_id(const string &value) {
    if (value.size() < 1 || value.size() > 16) throw CliError("SYNTAX");
    for (char ch : value) {
        if (!isalnum(static_cast<unsigned char>(ch)) && ch != '_' && ch != '-') throw CliError("SYNTAX");
    }
    return value;
}

void engine::lex_ensure(const Args &args, initializer_list<string> allowed,
                        initializer_list<string> required) {
    for (const auto &entry : args) {
        if (find(allowed.begin(), allowed.end(), entry.first) == allowed.end()) throw CliError("SYNTAX");
    }
    for (const string &key : required) {
        if (args.count(key) == 0) throw CliError("SYNTAX");
    }
}
