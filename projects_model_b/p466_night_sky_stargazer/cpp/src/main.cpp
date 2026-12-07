#include "common.hpp"
using namespace std;
using namespace engine;

namespace {
string upper(string text) {
    for (char &ch : text) ch = static_cast<char>(toupper(ch));
    return text;
}

void dispatch(const vector<string> &tokens, Registry &registry,
              OperationEngine &engine, const MetricsCalculator &metrics, bool &stop) {
    const string command = upper(tokens[0]);
    const vector<string> args(tokens.begin() + 1, tokens.end());
    if (command == "EXIT" || command == "QUIT") {
        stop = true;
    } else if (command == "REGISTER") {
        const string id = engine.registerObject(args);
        cout << "OK REGISTERED " << id << "\n";
    } else if (command == "UPDATE") {
        const string id = engine.updateObject(args);
        cout << "OK UPDATED " << id << "\n";
    } else if (command == "REMOVE") {
        const string id = engine.removeObject(args);
        cout << "OK REMOVED " << id << "\n";
    } else if (command == "ROLLBACK") {
        if (args.size() != 1) reject(Status::Syntax);
        const i64 steps = parseInt(args[0], 0, 128);
        engine.rollback(static_cast<int>(steps));
        cout << "OK ROLLBACK " << steps << "\n";
    } else if (command == "FILTER") {
        const auto rows = filterObjects(registry, parseFilter(args));
        cout << "FILTER " << rows.size() << "\n";
        for (const Celestial *object : rows) cout << metrics.formatObject(*object) << "\n";
    } else if (command == "LEADERBOARD") {
        if (args.size() != 1) reject(Status::Syntax);
        const i64 limit = parseInt(args[0], 1, 128);
        const auto rows = leaderboard(registry, static_cast<int>(limit));
        cout << "LEADERBOARD " << rows.size() << "\n";
        for (const Celestial *object : rows) cout << metrics.formatObject(*object) << "\n";
    } else if (command == "REPORT") {
        if (!args.empty()) reject(Status::Syntax);
        cout << metrics.report(registry) << "\n";
    } else {
        reject(Status::Unknown);
    }
}
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    Registry registry;
    Journal journal;
    OperationEngine engine(registry, journal);
    const MetricsCalculator metrics;
    string line;
    while (getline(cin, line)) {
        const vector<string> tokens = lexLine(line);
        if (tokens.empty()) continue;
        bool stop = false;
        try {
            dispatch(tokens, registry, engine, metrics, stop);
        } catch (const ProtocolError &error) {
            cout << "ERR " << statusCode(error.status()) << "\n";
        } catch (const exception &) {
            cout << "ERR INTERNAL\n";
        }
        if (stop) break;
    }
    return 0;
}
