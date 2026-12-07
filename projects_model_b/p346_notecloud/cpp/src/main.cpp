#include "common.hpp"

using namespace std;
using namespace engine;

namespace {

vector<string> dispatch(const string& cmd, const Params& params,
                        OperationEngine& engine) {
    if (cmd == "REGISTER") {
        return engine.run_register(params);
    }
    if (cmd == "ADD") {
        return engine.run_add(params);
    }
    if (cmd == "UPDATE") {
        return engine.run_update(params);
    }
    if (cmd == "REMOVE") {
        return engine.run_remove(params);
    }
    if (cmd == "ROLLBACK") {
        return engine.run_rollback(params);
    }
    if (cmd == "FILTER") {
        return evaluate_filter(engine.reg, params);
    }
    if (cmd == "REPORT") {
        return build_report(engine.reg, params);
    }
    throw ProtocolError("UNKNOWN_CMD");
}

}  // namespace

int main() {
    ios::sync_with_stdio(false);
    Registry reg;
    Journal journal;
    OperationEngine engine(reg, journal);
    vector<string> sink;
    string raw;
    bool stopped = false;
    while (!stopped && getline(cin, raw)) {
        string line = trim_text(raw);
        if (line.empty()) {
            continue;
        }
        try {
            string cmd;
            Params params = tokenize(line, cmd);
            if (cmd == "EXIT" || cmd == "QUIT") {
                if (!params.empty()) {
                    throw ProtocolError("ARGS");
                }
                break;
            }
            vector<string> rendered = dispatch(cmd, params, engine);
            sink.insert(sink.end(), rendered.begin(), rendered.end());
        } catch (const ProtocolError& err) {
            sink.push_back("ERR " + err.code);
        }
    }
    for (const string& line : sink) {
        cout << line << "\n";
    }
    return 0;
}
