#include "common.hpp"
using namespace std;
namespace engine {

static vector<string> dispatch(Engine &engine, const string &command, const Args &args) {
    if (command == "REGISTER") return engine.registerProvider(args);
    if (command == "UPDATE") return engine.update(args);
    if (command == "QUOTE") return engine.quote(args);
    if (command == "FILTER") {
        pair<string, size_t> request = filterRequest(args);
        return renderFilter(filterQuotes(engine.registry.quotes, request.first,
                                         static_cast<i64>(request.second)));
    }
    if (command == "LEADERBOARD") {
        i64 limit = kRequest(args);
        return renderLeaderboard(leaderboard(engine.registry.quotes,
                                             static_cast<size_t>(limit)));
    }
    if (command == "ROLLBACK") return engine.rollback(args);
    if (command == "REPORT") {
        if (!args.empty()) throw Error{"BAD_SYNTAX"};
        return renderReport(statistics(engine.registry.quotes),
                            engine.registry.providerCount());
    }
    throw Error{"UNKNOWN_COMMAND"};
}

static void run() {
    Engine engine;
    string raw;
    while (getline(cin, raw)) {
        size_t begin = raw.find_first_not_of(" \t\r");
        if (begin == string::npos) continue;
        size_t end = raw.find_last_not_of(" \t\r");
        string line = raw.substr(begin, end - begin + 1);
        string exitWord = line;
        for (char &ch : exitWord) ch = static_cast<char>(toupper(ch));
        if (exitWord == "EXIT" || exitWord == "QUIT") break;
        try {
            Args args;
            string command = parseLine(line, args);
            vector<string> replies = dispatch(engine, command, args);
            for (const string &reply : replies) cout << reply << '\n';
        } catch (const Error &error) {
            cout << "ERR " << error.code << '\n';
        } catch (...) {
            cout << "ERR INTERNAL\n";
        }
    }
}
}  // namespace engine

int main() {
    engine::run();
    return 0;
}
