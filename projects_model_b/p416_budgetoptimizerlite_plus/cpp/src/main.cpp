#include "common.hpp"
using namespace std;
using namespace engine;

namespace {
struct DispatchResult {
    vector<string> lines;
    bool stop;
};

DispatchResult dispatch(const string &command, const Fields &fields, OperationEngine &engine) {
    if (command == "EXIT" || command == "QUIT") {
        requireFields(fields, {});
        return DispatchResult{{}, true};
    }
    if (command == "REGISTER") return DispatchResult{engine.registerPlan(fields), false};
    if (command == "RECORD") return DispatchResult{engine.recordEntry(fields), false};
    if (command == "UPDATE") return DispatchResult{engine.updatePlan(fields), false};
    if (command == "REMOVE") return DispatchResult{engine.removePlan(fields), false};
    if (command == "REPORT") return DispatchResult{engine.reportPlan(fields), false};
    if (command == "RANK") return DispatchResult{engine.rankPlans(fields), false};
    if (command == "ROLLBACK") return DispatchResult{engine.rollbackState(fields), false};
    throw EngineError(Status::Syntax, "command");
}
} // namespace

int main() {
    Repository repository;
    JournalLog journal;
    OperationEngine engine(repository, journal);
    string raw;
    while (getline(cin, raw)) {
        try {
            optional<ParsedLine> parsed = tokenizeLine(raw);
            if (!parsed) continue;
            DispatchResult result = dispatch(parsed->command, parsed->fields, engine);
            for (const string &line : result.lines) cout << line << '\n';
            if (result.stop) break;
        } catch (const EngineError &error) {
            cout << "ERR " << statusCode(error.status) << '\n';
        } catch (const exception &) {
            cout << "ERR E_INTERNAL\n";
        }
    }
    return 0;
}
