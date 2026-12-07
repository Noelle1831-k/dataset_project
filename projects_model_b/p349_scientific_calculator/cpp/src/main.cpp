#include "common.hpp"
using namespace std;
using namespace engine;

namespace engine {
struct CommandResult {
    vector<string> lines;
    bool stop;
};

string upper(string text) {
    transform(text.begin(), text.end(), text.begin(),
              [](unsigned char ch) { return static_cast<char>(toupper(ch)); });
    return text;
}

vector<string> handleSet(Registry &registry, JournalLog &journal,
                         const vector<string> &parts) {
    if (parts.size() != 3) throw EngineError("ARG");
    if (!isIdentifier(parts[1])) throw EngineError("ARG");
    i64 value = parseIntStrict(parts[2]);
    journal.capture(registry);
    registry.setVariable(parts[1], value);
    return {"OK SET name=" + parts[1] + " value=" + to_string(value) +
            " rev=" + to_string(registry.revision())};
}

vector<string> handleEval(Registry &registry, JournalLog &journal,
                          const vector<string> &parts) {
    if (parts.size() < 3) throw EngineError("ARG");
    if (!isIdentifier(parts[1])) throw EngineError("ARG");
    if (registry.getCalculation(parts[1]) != nullptr) throw EngineError("DUP");
    string expression;
    for (size_t index = 2; index < parts.size(); ++index) {
        if (index != 2) expression += " ";
        expression += parts[index];
    }
    EvalResult result = evaluate(registry, expression);
    journal.capture(registry);
    Calculation calc = buildCalculation(parts[1], result.expr, result.value);
    registry.addCalculation(calc);
    return {"OK EVAL id=" + calc.calcId + " value=" + to_string(calc.value) +
            " band=" + calc.band};
}

CommandResult dispatch(Registry &registry, JournalLog &journal, const string &line) {
    vector<string> parts = splitLine(line);
    if (parts.empty()) return CommandResult{{}, false};
    string command = upper(parts[0]);
    if (command == "EXIT" || command == "QUIT") {
        if (parts.size() != 1) throw EngineError("ARG");
        return CommandResult{{}, true};
    }
    if (command == "SET") return CommandResult{handleSet(registry, journal, parts), false};
    if (command == "EVAL") return CommandResult{handleEval(registry, journal, parts), false};
    if (command == "INSPECT") {
        if (parts.size() != 2 || !isIdentifier(parts[1])) throw EngineError("ARG");
        const Calculation *calc = registry.getCalculation(parts[1]);
        if (calc == nullptr) throw EngineError("NOT_FOUND");
        return CommandResult{{"OK INSPECT id=" + calc->calcId + " expr=" + calc->expr +
                              " value=" + to_string(calc->value) + " band=" + calc->band},
                             false};
    }
    if (command == "FILTER") {
        FilterCriteria criteria = parseFilters(vector<string>(parts.begin() + 1, parts.end()));
        vector<Calculation> selected = filterCalculations(registry.allCalculations(), criteria);
        return CommandResult{{"OK FILTER count=" + to_string(selected.size()) +
                              " ids=" + formatIds(selected)}, false};
    }
    if (command == "LEADERBOARD") {
        if (parts.size() != 2) throw EngineError("ARG");
        i64 limit = parseIntStrict(parts[1]);
        vector<Calculation> ranked = leaderboard(registry.allCalculations(), limit);
        return CommandResult{{"OK LEADERBOARD k=" + to_string(limit) +
                              " count=" + to_string(ranked.size()) +
                              " items=" + formatRanked(ranked)}, false};
    }
    if (command == "ROLLBACK") {
        if (parts.size() != 2) throw EngineError("ARG");
        i64 steps = parseIntStrict(parts[1]);
        i64 restored = journal.rollback(registry, steps);
        return CommandResult{{"OK ROLLBACK restored=" + to_string(restored) +
                              " rev=" + to_string(registry.revision())}, false};
    }
    if (command == "REPORT") {
        if (parts.size() != 1) throw EngineError("ARG");
        return CommandResult{{renderReport(buildReport(registry.allCalculations()))}, false};
    }
    throw EngineError("UNKNOWN");
}
}  // namespace engine

int main() {
    Registry registry;
    JournalLog journal;
    string line;
    while (getline(cin, line)) {
        if (splitLine(line).empty()) continue;
        try {
            CommandResult result = dispatch(registry, journal, line);
            for (const string &output : result.lines) cout << output << '\n';
            if (result.stop) break;
        } catch (const EngineError &error) {
            cout << "ERR " << error.code << '\n';
        } catch (...) {
            cout << "ERR ARG\n";
        }
    }
    return 0;
}
