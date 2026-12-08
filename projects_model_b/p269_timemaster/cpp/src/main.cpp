#include "common.hpp"

using namespace std;
using namespace engine;

namespace {
struct Result {
    vector<string> lines;
    bool stop = false;
};

Result dispatch(OperationEngine &engine, const Command &command) {
    Result result;
    if (command.verb == "INIT") {
        result.lines.push_back(engine.init(command.args));
    } else if (command.verb == "ADD") {
        result.lines.push_back(engine.add(command.args));
    } else if (command.verb == "PROGRESS") {
        result.lines.push_back(engine.progress(command.args));
    } else if (command.verb == "REMOVE") {
        result.lines.push_back(engine.remove(command.args));
    } else if (command.verb == "ROLLBACK") {
        result.lines.push_back(engine.rollback(command.args));
    } else if (command.verb == "FILTER") {
        if (!engine.registry().initialized()) throw Fault("INIT");
        result.lines = filterTasks(engine.registry(), command.args);
    } else if (command.verb == "REPORT") {
        if (!command.args.empty()) throw Fault("ARG");
        if (!engine.registry().initialized()) throw Fault("INIT");
        result.lines = computeReport(engine.registry());
    } else if (command.verb == "EXIT" || command.verb == "QUIT") {
        if (!command.args.empty()) throw Fault("ARG");
        result.lines.push_back("BYE");
        result.stop = true;
    } else {
        throw Fault("CMD");
    }
    return result;
}
}  // namespace

int main(void) {
    Registry registry;
    JournalLog journal;
    OperationEngine engine(registry, journal);
    string line;
    while (getline(cin, line)) {
        try {
            Command command = parseLine(line);
            if (command.verb.empty()) continue;
            Result result = dispatch(engine, command);
            for (const string &output : result.lines) cout << output << '\n';
            if (result.stop) break;
        } catch (const Fault &fault) {
            cout << "ERR " << fault.code << '\n';
        } catch (const exception &) {
            cout << "ERR INTERNAL\n";
        } catch (...) {
            cout << "ERR INTERNAL\n";
        }
    }
    return 0;
}
