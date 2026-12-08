#include "common.hpp"

#include <iostream>
#include <sstream>

using namespace std;
using namespace engine;

namespace {

bool is_blank(char ch) {
    return ch == ' ' || ch == '\t' || ch == '\n' || ch == '\r'
           || ch == '\f' || ch == '\v';
}

string trim_line(const string &text) {
    size_t begin = 0;
    while (begin < text.size() && is_blank(text[begin])) {
        ++begin;
    }
    size_t end = text.size();
    while (end > begin && is_blank(text[end - 1])) {
        --end;
    }
    return text.substr(begin, end - begin);
}

const vector<string> &schema_for(const string &cmd, bool &known) {
    static const vector<string> REGISTER_KEYS{
        "id", "path", "bytes", "files", "tier", "depth", "status"};
    static const vector<string> UPDATE_KEYS{
        "id", "bytes", "files", "depth", "tier", "status"};
    static const vector<string> REMOVE_KEYS{"id"};
    static const vector<string> ROLLBACK_KEYS{"steps"};
    static const vector<string> FILTER_KEYS{
        "tier", "status", "min_bytes", "max_bytes", "depth", "sort", "order", "limit"};
    static const vector<string> EMPTY_KEYS;
    known = true;
    if (cmd == "REGISTER") {
        return REGISTER_KEYS;
    }
    if (cmd == "UPDATE") {
        return UPDATE_KEYS;
    }
    if (cmd == "REMOVE") {
        return REMOVE_KEYS;
    }
    if (cmd == "ROLLBACK") {
        return ROLLBACK_KEYS;
    }
    if (cmd == "FILTER") {
        return FILTER_KEYS;
    }
    if (cmd == "REPORT") {
        return EMPTY_KEYS;
    }
    if (cmd == "INSPECT") {
        return REMOVE_KEYS;
    }
    known = false;
    return EMPTY_KEYS;
}

vector<string> dispatch(OperationEngine &engine, const string &cmd,
                        const map<string, string> &pairs) {
    if (cmd == "REGISTER") {
        return {engine.register_entity(pairs)};
    }
    if (cmd == "UPDATE") {
        return {engine.update_entity(pairs)};
    }
    if (cmd == "REMOVE") {
        return {engine.remove_entity(pairs)};
    }
    if (cmd == "ROLLBACK") {
        return {engine.rollback(pairs)};
    }
    if (cmd == "FILTER") {
        return met_filter(engine.registry, pairs);
    }
    if (cmd == "REPORT") {
        return met_report(engine.registry, ops_pressure(engine.registry.total_bytes()));
    }
    auto it = pairs.find("id");
    if (it == pairs.end()) {
        throw CliError{Status::ArgRequired, "missing id"};
    }
    return {met_inspect(engine.registry, lex_id(it->second))};
}

}  // namespace

int main() {
    OperationEngine engine;
    string raw;
    while (getline(cin, raw)) {
        string line = trim_line(raw);
        if (line.empty() || line[0] == '#') {
            continue;
        }
        try {
            string cmd;
            vector<string> tokens;
            lex_tokenize(line, cmd, tokens);
            if (cmd == "EXIT" || cmd == "QUIT") {
                break;
            }
            bool known = false;
            const vector<string> &allowed = schema_for(cmd, known);
            if (!known) {
                throw CliError{Status::Syntax, "unknown command " + cmd};
            }
            map<string, string> pairs = lex_pairs(tokens, allowed);
            for (const string &output : dispatch(engine, cmd, pairs)) {
                cout << output << "\n";
            }
        } catch (const CliError &err) {
            cout << "ERR " << status_text(err.code) << "\n";
        } catch (const std::exception &) {
            cout << "ERR INTERNAL\n";
        }
    }
    return 0;
}
