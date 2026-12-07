#include "common.hpp"

using namespace std;
using namespace engine;

struct Outcome {
    vector<string> lines;
    bool stop = false;
};

static vector<string> tail_tokens(const vector<string> &tokens, size_t start) {
    return vector<string>(tokens.begin() + static_cast<std::ptrdiff_t>(start), tokens.end());
}

static Outcome dispatch(const vector<string> &tokens, OperationEngine &engine,
                        Registry &registry) {
    string command = upper_text(tokens[0]);
    if (command == "EXIT" || command == "QUIT") {
        if (tokens.size() != 1) throw ProtocolError("ARGS");
        return Outcome{{}, true};
    }
    if (command == "REGISTER") {
        Concept concept = engine.register_concept(tokens);
        return Outcome{{"OK REGISTER id=" + concept.concept_id
                        + " score=" + to_string(concept.score())}, false};
    }
    if (command == "UPDATE") {
        Concept concept = engine.update(tokens);
        return Outcome{{"OK UPDATE id=" + concept.concept_id
                        + " score=" + to_string(concept.score())}, false};
    }
    if (command == "REMOVE") {
        Concept concept = engine.remove(tokens);
        return Outcome{{"OK REMOVE id=" + concept.concept_id}, false};
    }
    if (command == "ROLLBACK") {
        i64 reverted = engine.rollback(tokens);
        return Outcome{{"OK ROLLBACK reverted=" + to_string(reverted)}, false};
    }
    if (command == "FILTER") {
        FilterResult result = filter_concepts(registry, tail_tokens(tokens, 1));
        vector<string> lines = {
            "RESULT total=" + to_string(result.total)
            + " shown=" + to_string(result.visible.size())
        };
        for (const Concept &item : result.visible) lines.push_back(format_concept(item));
        return Outcome{lines, false};
    }
    if (command == "LEADERBOARD") {
        vector<Concept> rows = leaderboard(registry, tokens);
        vector<string> lines = {"RESULT count=" + to_string(rows.size())};
        for (size_t index = 0; index < rows.size(); ++index) {
            lines.push_back("RANK " + to_string(index + 1) + " " + rows[index].concept_id
                            + " " + to_string(rows[index].score()));
        }
        return Outcome{lines, false};
    }
    if (command == "REPORT") {
        if (tokens.size() != 1) throw ProtocolError("ARGS");
        return Outcome{{format_report(build_report(registry))}, false};
    }
    throw ProtocolError("COMMAND");
}

static Outcome process_line(const string &raw, OperationEngine &engine,
                            Registry &registry) {
    vector<string> tokens = tokenize(raw);
    if (tokens.empty()) return Outcome{};
    try {
        return dispatch(tokens, engine, registry);
    } catch (const ProtocolError &error) {
        return Outcome{{"ERR " + error.code}, false};
    } catch (const exception &) {
        return Outcome{{"ERR INTERNAL"}, false};
    }
}

int main() {
    ios::sync_with_stdio(false);
    Registry registry;
    Journal journal;
    OperationEngine engine(registry, journal);
    string raw;
    while (getline(cin, raw)) {
        Outcome outcome = process_line(raw, engine, registry);
        for (const string &line : outcome.lines) cout << line << '\n';
        if (outcome.stop) break;
    }
    return 0;
}
