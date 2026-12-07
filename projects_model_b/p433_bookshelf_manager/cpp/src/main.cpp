#include "common.hpp"
using namespace std;
using namespace engine;

static bool is_command(const string &name) {
    const vector<string> names = {"REGISTER", "UPDATE", "REMOVE", "FILTER",
                                  "LEADERBOARD", "REPORT", "ROLLBACK"};
    return find(names.begin(), names.end(), name) != names.end();
}

static void append(vector<string> &output, const vector<string> &lines) {
    output.insert(output.end(), lines.begin(), lines.end());
}

static bool route(const vector<string> &parts, Registry &registry, Journal &journal,
                  OperationEngine &engine, vector<string> &output) {
    if (parts.empty()) return false;
    string name = parts[0];
    transform(name.begin(), name.end(), name.begin(), [](unsigned char ch) {
        return static_cast<char>(toupper(ch));
    });
    if (name == "EXIT" || name == "QUIT") return true;
    if (!is_command(name)) {
        output.push_back("ERR SYNTAX");
        return false;
    }
    if (name == "REPORT") {
        if (parts.size() != 1) {
            output.push_back("ERR ARG");
        } else {
            append(output, met_report(registry, engine.counters()));
        }
        return false;
    }
    vector<string> tokens(parts.begin() + 1, parts.end());
    Decoded decoded = lex_parse_kv(tokens, {});
    if (!decoded.ok) {
        output.push_back(decoded.error);
        return false;
    }
    const map<string, string> &fields = decoded.fields;
    if (name == "REGISTER") {
        output.push_back(engine.register_book(fields));
    } else if (name == "UPDATE") {
        output.push_back(engine.update_book(fields));
    } else if (name == "REMOVE") {
        output.push_back(engine.remove_book(fields));
    } else if (name == "FILTER") {
        LineResult result = srch_filter(registry.all(), fields);
        if (!result.ok) {
            output.push_back(result.error);
        } else {
            output.push_back("FILTER " + to_string(result.lines.size()));
            append(output, result.lines);
        }
    } else if (name == "LEADERBOARD") {
        LineResult result = srch_leaderboard(registry.all(), fields);
        if (!result.ok) {
            output.push_back(result.error);
        } else {
            output.push_back("LEADERBOARD " + to_string(result.lines.size()));
            append(output, result.lines);
        }
    } else {
        string steps_text = fields.count("steps") ? fields.at("steps") : "";
        NumResult steps = lex_parse_int(steps_text, 1, 100);
        if (!steps.ok) {
            output.push_back(steps.error);
        } else if (fields.size() != 1) {
            output.push_back("ERR ARG");
        } else {
            i64 applied = journal.rollback(steps.value, registry);
            if (applied == 0) {
                output.push_back("ERR EMPTY");
            } else {
                output.push_back("OK ROLLBACK " + to_string(applied));
            }
        }
    }
    return false;
}

int main() {
    Registry registry;
    Journal journal;
    OperationEngine engine(registry, journal);
    vector<string> output;
    string line;
    bool stopped = false;
    while (!stopped && getline(cin, line)) {
        vector<string> parts = lex_tokenize(line);
        stopped = route(parts, registry, journal, engine, output);
    }
    for (const string &row : output) cout << row << '\n';
    return 0;
}
