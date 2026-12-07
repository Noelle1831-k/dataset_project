#include "common.hpp"
using namespace std;
using namespace engine;
class Application {
public:
    vector<string> execute(const string& line, bool& stop) {
        string verb;
        Fields fields = parseLine(line, verb);
        stop = false;
        if (verb.empty()) return {};
        if (verb == "EXIT" || verb == "QUIT") {
            stop = true;
            return {};
        }
        if (verb == "REGISTER") return ops_.add(fields);
        if (verb == "UPDATE") return ops_.update(fields);
        if (verb == "REMOVE") return ops_.remove(fields);
        if (verb == "ROLLBACK") return ops_.rollback(fields);
        if (verb == "FILTER") return filter(fields);
        if (verb == "LEADERBOARD") return leaderboard(fields);
        if (verb == "REPORT") return report(fields);
        throw EngineError("ERR UNKNOWN");
    }
private:
    vector<string> filter(const Fields& fields) {
        if (fields.find("id") != fields.end()) return ops_.detail(fields);
        requireFields(fields, {"archetype"});
        if (registry_.count() == 0) throw EngineError("ERR EMPTY");
        string archetype = fields.at("archetype");
        transform(archetype.begin(), archetype.end(), archetype.begin(),
                  [](unsigned char c) { return toupper(c); });
        vector<Strategy> rows = filterItems(registry_.all(), archetype);
        vector<string> lines{"OK FILTERED " + to_string(rows.size())};
        for (const Strategy& row : rows) lines.push_back(rowText(row));
        return lines;
    }
    vector<string> leaderboard(const Fields& fields) {
        requireFields(fields, {"k"});
        if (registry_.count() == 0) throw EngineError("ERR EMPTY");
        i64 k = asInt(fields.at("k"));
        if (k <= 0) throw EngineError("ERR ARG");
        vector<Strategy> rows = topK(registry_.all(), k);
        vector<string> lines{"OK LEADERBOARD " + to_string(rows.size())};
        for (size_t i = 0; i < rows.size(); ++i) {
            lines.push_back(to_string(i + 1) + " " + rowText(rows[i]));
        }
        return lines;
    }
    vector<string> report(const Fields& fields) {
        requireFields(fields, {});
        if (registry_.count() == 0) throw EngineError("ERR EMPTY");
        return {reportLine(registry_.all())};
    }
    Registry registry_;
    JournalLog journal_;
    OperationEngine ops_{registry_, journal_};
};
vector<string> runLines(const vector<string>& input) {
    Application app;
    vector<string> output;
    for (const string& line : input) {
        try {
            bool stop = false;
            vector<string> rows = app.execute(line, stop);
            output.insert(output.end(), rows.begin(), rows.end());
            if (stop) break;
        } catch (const EngineError& error) {
            output.push_back(error.code);
        }
    }
    return output;
}
int main() {
    vector<string> lines;
    string line;
    while (getline(cin, line)) lines.push_back(line);
    vector<string> output = runLines(lines);
    for (const string& row : output) cout << row << "\n";
    return 0;
}
