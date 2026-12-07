#include "common.hpp"
using namespace std;
using namespace engine;

struct Result {
    vector<string> lines;
    bool stop = false;
};

static Result dispatch(const Command& command, OperationEngine& operations,
                       const Registry& registry) {
    if (command.name == "EXIT" || command.name == "QUIT") {
        if (!command.fields.empty()) throw EngineError("SYNTAX");
        return {{}, true};
    }
    if (command.name == "REGISTER") return {{operations.register_song(command)}, false};
    if (command.name == "UPDATE") return {{operations.update_song(command)}, false};
    if (command.name == "REMOVE") return {{operations.remove_song(command)}, false};
    if (command.name == "ROLLBACK") return {{operations.rollback(command)}, false};
    if (command.name == "FILTER") return {srch_filter(registry, command), false};
    if (command.name == "PLAYLIST") return {srch_playlist(registry, command), false};
    if (command.name == "REPORT") return {{met_report(registry, command)}, false};
    throw EngineError("UNKNOWN_COMMAND");
}

int main(void) {
    Registry registry;
    JournalLog journal;
    OperationEngine operations(registry, journal);
    string raw;
    while (getline(cin, raw)) {
        if (lex_blank(raw)) continue;
        try {
            Command command = lex_parse(raw);
            Result result = dispatch(command, operations, registry);
            for (const string& line : result.lines) cout << line << '\n';
            if (result.stop) break;
        } catch (const EngineError& error) {
            cout << "ERR " << error.code << '\n';
        } catch (const exception&) {
            cout << "ERR INTERNAL\n";
        }
    }
    return 0;
}
