#include "common.hpp"

using namespace std;
using namespace engine;

namespace {
string error_line(const LexError &error) {
    if (error.code == "ARG") {
        return "ERR ARG field=" + error.field;
    }
    if (error.code == "UNKNOWN") {
        return "ERR UNKNOWN cmd=" + error.field;
    }
    return "ERR SYNTAX";
}

vector<string> dispatch(const string &command, const FieldMap &fields,
                        OperationEngine &engine) {
    if (command == "INIT") {
        return engine.init(fields);
    }
    if (command == "PLACE") {
        return engine.place(fields);
    }
    if (command == "LINK") {
        return engine.link(fields);
    }
    if (command == "REMOVE") {
        return engine.remove(fields);
    }
    if (command == "ROLLBACK") {
        return engine.rollback(fields);
    }
    if (command == "QUERY") {
        engine.ensure_active();
        return query_tiles(engine.registry, fields);
    }
    if (command == "REPORT") {
        engine.ensure_active();
        return render_report(engine.registry);
    }
    return {};
}
}  // namespace

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    Registry registry;
    Journal journal;
    OperationEngine engine(registry, journal);
    string line;
    while (getline(cin, line)) {
        try {
            const Tokenized tokenized = parse_command(line);
            if (tokenized.blank) {
                continue;
            }
            if (tokenized.command == "EXIT" || tokenized.command == "QUIT") {
                break;
            }
            const vector<string> output =
                dispatch(tokenized.command, tokenized.fields, engine);
            for (const string &text : output) {
                cout << text << '\n';
            }
        } catch (const LexError &error) {
            cout << error_line(error) << '\n';
        } catch (const EngineError &error) {
            cout << error.line << '\n';
        } catch (...) {
            cout << "ERR SYNTAX" << '\n';
        }
    }
    return 0;
}
