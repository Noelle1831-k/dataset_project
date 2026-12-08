#include "common.hpp"

using namespace std;
using namespace engine;

namespace {

bool dispatch(const string &command, const Args &args, Engine &engine,
              Registry &registry, vector<string> &lines) {
    if (command == "EXIT" || command == "QUIT") return true;
    if (command == "CREATE") lines = engine.create(args);
    else if (command == "TRAIN") lines = engine.train(args);
    else if (command == "EQUIP") lines = engine.equip(args);
    else if (command == "REMOVE") lines = engine.remove(args);
    else if (command == "ROLLBACK") lines = engine.rollback(args);
    else if (command == "INSPECT") lines = engine.inspect(args);
    else if (command == "REPORT") lines = srch_render_report(registry.all(), args);
    else throw EngineFailure{Status::Unknown, "cmd=" + command};
    return false;
}

void print_failure(Status status, const string &detail) {
    cout << "ERR " << status_name(status);
    if (!detail.empty()) cout << ' ' << detail;
    cout << '\n';
}

} // namespace

int main(void) {
    ios::sync_with_stdio(false);
    Registry registry;
    Journal journal(&registry);
    Engine engine{&registry, &journal};
    string raw;
    while (getline(cin, raw)) {
        try {
            Parsed parsed = lex_tokenize(raw);
            if (parsed.command.empty()) continue;
            vector<string> lines;
            bool stop = dispatch(parsed.command, parsed.args, engine, registry, lines);
            for (const string &line : lines) cout << line << '\n';
            if (stop) break;
        } catch (const LexFailure &failure) {
            print_failure(failure.status, "");
        } catch (const EngineFailure &failure) {
            print_failure(failure.status, failure.detail);
        } catch (const exception &) {
            print_failure(Status::Internal, "");
        }
    }
    return 0;
}
