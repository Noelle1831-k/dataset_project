#include "common.hpp"

using namespace std;
using namespace engine;

namespace {

vector<string> dispatch(OperationEngine& engine, const string& name, const Params& params) {
    if (name == "REGISTER") {
        return engine.register_racer(params);
    }
    if (name == "TUNE") {
        return engine.tune(params);
    }
    if (name == "ADVANCE") {
        return engine.advance(params);
    }
    if (name == "REMOVE") {
        return engine.remove(params);
    }
    if (name == "ROLLBACK") {
        return engine.rollback(params);
    }
    if (name == "LEADERBOARD") {
        return leaderboard(engine.registry(), params);
    }
    if (name == "REPORT") {
        return report(engine.registry(), params, engine.tick());
    }
    throw ProtocolError(Status::Unknown);
}

string trim_line(const string& raw) {
    size_t first = raw.find_first_not_of(" \t\r\n");
    if (first == string::npos) {
        return "";
    }
    size_t last = raw.find_last_not_of(" \t\r\n");
    return raw.substr(first, last - first + 1);
}

}  // namespace

int main() {
    OperationEngine engine;
    string raw;
    while (getline(cin, raw)) {
        string line = trim_line(raw);
        if (line.empty()) {
            continue;
        }
        try {
            string name;
            Params params;
            tokenize(line, name, params);
            if (name == "EXIT" || name == "QUIT") {
                if (!params.empty()) {
                    throw ProtocolError(Status::BadArg);
                }
                break;
            }
            vector<string> output = dispatch(engine, name, params);
            for (const string& row : output) {
                cout << row << '\n';
            }
        } catch (const ProtocolError& error) {
            cout << "ERR " << status_text(error.code) << '\n';
        } catch (...) {
            cout << "ERR ARG\n";
        }
    }
    return 0;
}
