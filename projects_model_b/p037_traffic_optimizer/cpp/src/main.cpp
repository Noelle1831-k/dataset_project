#include "common.hpp"
using namespace std;
using namespace engine;

vector<string> mutate(Registry &registry, Journal &journal,
                      vector<string> (*operation)(Registry &, const vector<string> &),
                      const vector<string> &args) {
    journal.remember(registry);
    try {
        return operation(registry, args);
    } catch (...) {
        journal.discard();
        throw;
    }
}

vector<string> handle(Registry &registry, Journal &journal, const string &verb,
                      const vector<string> &args) {
    if (verb == "EXIT" || verb == "QUIT") return {};
    if (verb == "ROLLBACK") {
        KeyValues kv;
        lexParseKv(args, {"steps"}, kv);
        return journal.rollback(registry, lexDecodeInt(lexGet(kv, "steps"), 1, 1000000LL));
    }
    if (verb == "FILTER") return srchFilter(registry, args);
    if (verb == "REPORT") {
        if (!args.empty()) throw runtime_error("SYNTAX");
        return metReport(registry);
    }
    if (verb == "ROUTE") return opsRoute(registry, args);
    if (verb == "REGISTER") return mutate(registry, journal, opsRegister, args);
    if (verb == "UPDATE") return mutate(registry, journal, opsUpdate, args);
    if (verb == "REMOVE") return mutate(registry, journal, opsRemove, args);
    throw runtime_error("SYNTAX");
}

int main() {
    ios::sync_with_stdio(false);
    Registry registry;
    Journal journal;
    string line;
    while (getline(cin, line)) {
        vector<string> parts = lexSplit(line);
        if (parts.empty()) continue;
        string verb = lexUpper(parts[0]);
        vector<string> args(parts.begin() + 1, parts.end());
        if (verb == "EXIT" || verb == "QUIT") break;
        try {
            for (const string &output : handle(registry, journal, verb, args)) cout << output << '\n';
        } catch (const exception &error) {
            string code = error.what();
            if (code != "SYNTAX" && code != "ARG" && code != "EXISTS" &&
                code != "NOT_FOUND" && code != "NO_ROUTE" && code != "NO_HISTORY") code = "ARG";
            cout << "ERR " << code << '\n';
        } catch (...) {
            cout << "ERR ARG\n";
        }
    }
    return 0;
}
