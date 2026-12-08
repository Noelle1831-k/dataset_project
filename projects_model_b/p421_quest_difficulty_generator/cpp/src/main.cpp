#include "common.hpp"
using namespace std;
using namespace engine;

namespace {
OperationResult dispatch(OperationEngine& engine, const string& line) {
    const ParsedLine parsed = parse_line(line);
    if (parsed.command.empty()) return {};
    if (parsed.command == "EXIT" || parsed.command == "QUIT") {
        require_keys(parsed.fields, {});
        OperationResult result;
        result.lines.push_back("OK BYE");
        result.stop = true;
        return result;
    }
    if (parsed.command == "REGISTER") return engine.register_quest(parsed.fields);
    if (parsed.command == "UPDATE") return engine.update_quest(parsed.fields);
    if (parsed.command == "REMOVE") return engine.remove_quest(parsed.fields);
    if (parsed.command == "ROLLBACK") return engine.rollback_quest(parsed.fields);
    if (parsed.command == "FILTER") return render_filter(engine.registry(), parsed.fields);
    if (parsed.command == "REPORT") return render_report(engine.registry(), parsed.fields);
    throw EngineError(Status::Unknown);
}
}  // namespace

int main(void) {
    ios::sync_with_stdio(false);
    OperationEngine engine;
    string line;
    while (getline(cin, line)) {
        OperationResult result;
        try {
            result = dispatch(engine, line);
        } catch (const EngineError& error) {
            cout << "ERR " << status_name(error.status()) << '\n';
            continue;
        }
        for (const string& output : result.lines) cout << output << '\n';
        if (result.stop) break;
    }
    return 0;
}
