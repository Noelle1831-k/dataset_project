#include "common.hpp"
#include <iostream>

using namespace std;
using namespace engine;

namespace {

struct Outcome {
    bool ok = true;
    bool stop = false;
    string line;
    string code;
};

Outcome accepted(const string &line) {
    Outcome out;
    out.ok = true;
    out.line = line;
    return out;
}

Outcome rejected(const string &code) {
    Outcome out;
    out.ok = false;
    out.code = code;
    return out;
}

string lower_copy(const string &text) {
    string out = text;
    for (size_t i = 0; i < out.size(); ++i) {
        char c = out[i];
        if (c >= 'A' && c <= 'Z') {
            out[i] = static_cast<char>(c - 'A' + 'a');
        }
    }
    return out;
}

string upper_copy(const string &text) {
    string out = text;
    for (size_t i = 0; i < out.size(); ++i) {
        char c = out[i];
        if (c >= 'a' && c <= 'z') {
            out[i] = static_cast<char>(c - 'a' + 'A');
        }
    }
    return out;
}

Outcome run_query(const map<string, string> &fields, bool attached,
                  const Registry &registry, const SearchIndex &search,
                  const MetricsCalculator &metrics, string &code);

Outcome dispatch(OperationEngine &engine, Registry &registry, const JournalLog &journal,
                 const SearchIndex &search, const MetricsCalculator &metrics,
                 const string &word, const vector<string> &tokens) {
    string code;
    if (word == "EXIT" || word == "QUIT") {
        Outcome out;
        out.stop = true;
        return out;
    }
    if (word == "INIT") {
        map<string, string> fields;
        if (!lex_pairs(tokens, vector<string>{"home", "away", "mode"}, fields, code)) {
            return rejected(code);
        }
        string home;
        string away;
        string mode;
        if (!lex_team(fields, "home", home, code)) {
            return rejected(code);
        }
        if (!lex_team(fields, "away", away, code)) {
            return rejected(code);
        }
        if (!lex_choice(fields, "mode", kModes, mode, code)) {
            return rejected(code);
        }
        string line;
        if (!engine.init(home, away, mode, line, code)) {
            return rejected(code);
        }
        return accepted(line);
    }
    if (word == "STEP") {
        map<string, string> fields;
        if (!lex_pairs(tokens, vector<string>{"n"}, fields, code)) {
            return rejected(code);
        }
        i64 count = 0;
        if (!lex_int(fields, "n", 1, 50, count, code)) {
            return rejected(code);
        }
        string line;
        if (!engine.step(count, line, code)) {
            return rejected(code);
        }
        return accepted(line);
    }
    if (word == "FLAG") {
        map<string, string> fields;
        if (!lex_pairs(tokens, vector<string>{"team", "kind"}, fields, code)) {
            return rejected(code);
        }
        string ident;
        string kind;
        if (!lex_team(fields, "team", ident, code)) {
            return rejected(code);
        }
        if (!lex_choice(fields, "kind", kFlagKinds, kind, code)) {
            return rejected(code);
        }
        string line;
        if (!engine.flag(ident, kind, line, code)) {
            return rejected(code);
        }
        return accepted(line);
    }
    if (word == "UNDO") {
        string line;
        if (!engine.undo(line, code)) {
            return rejected(code);
        }
        return accepted(line);
    }
    if (word == "STATE") {
        string line;
        if (!engine.state(line, code)) {
            return rejected(code);
        }
        return accepted(line);
    }
    if (word == "STATS") {
        if (!engine.attached()) {
            return rejected("STATE");
        }
        return accepted(metrics.render_stats(engine.match(), journal));
    }
    if (word == "QUERY") {
        map<string, string> fields;
        if (!lex_pairs(tokens, vector<string>{"filter", "value"}, fields, code)) {
            return rejected(code);
        }
        return run_query(fields, engine.attached(), registry, search, metrics, code);
    }
    return rejected("SYNTAX");
}

Outcome run_query(const map<string, string> &fields, bool attached,
                  const Registry &registry, const SearchIndex &search,
                  const MetricsCalculator &metrics, string &code) {
    string filter;
    if (!lex_choice(fields, "filter", vector<string>{"KIND", "TEAM", "MODE"}, filter, code)) {
        return rejected(code);
    }
    map<string, string>::const_iterator it = fields.find("value");
    if (it == fields.end()) {
        return rejected("ARG");
    }
    const string value = it->second;
    if (!attached) {
        return rejected("STATE");
    }
    const string field = lower_copy(filter);
    const string probe = field == "team" ? lower_copy(value) : upper_copy(value);
    if (!search.matches(field, probe, registry)) {
        return rejected("ARG");
    }
    const i64 hits = search.count(field, probe);
    return accepted(metrics.render_query(hits, field, probe));
}

}  // namespace

int main() {
    Registry registry;
    JournalLog journal;
    OperationEngine engine(registry, journal);
    SearchIndex search(journal);
    MetricsCalculator metrics(registry);
    string raw;
    while (getline(cin, raw)) {
        string word;
        vector<string> tokens;
        if (!lex_split(raw, word, tokens)) {
            continue;
        }
        Outcome out = dispatch(engine, registry, journal, search, metrics, word, tokens);
        if (!out.ok) {
            cout << "ERR " << out.code << "\n";
        } else if (!out.line.empty()) {
            cout << out.line << "\n";
        }
        if (out.stop) {
            break;
        }
    }
    return 0;
}
