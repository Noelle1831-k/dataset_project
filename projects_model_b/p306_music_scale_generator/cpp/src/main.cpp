#include "common.hpp"
using namespace std;
using namespace engine;

static vector<string> inspect_command(OperationEngine &engine, const Params &params) {
    require_keys(params, {"id"}, {"id"});
    return render_inspect(engine.registry.require(id_arg(params)));
}

static vector<string> dispatch(OperationEngine &engine, const string &verb, const Params &params) {
    if (verb == "CREATE") {
        return render_operation(engine.create(params));
    }
    if (verb == "TRANSPOSE") {
        return render_operation(engine.transpose(params));
    }
    if (verb == "REMOVE") {
        return render_operation(engine.remove(params));
    }
    if (verb == "ROLLBACK") {
        return render_operation(engine.rollback(params));
    }
    if (verb == "FILTER") {
        return render_filter(filter_entities(engine.registry, params));
    }
    if (verb == "LEADERBOARD") {
        return render_leaderboard(rank_entities(engine.registry, params));
    }
    if (verb == "INSPECT") {
        return inspect_command(engine, params);
    }
    throw CommandError("SYNTAX");
}

int main(void) {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    OperationEngine engine;
    string line;
    while (getline(cin, line)) {
        if (line.find_first_not_of(" \t\r\n") == string::npos) {
            continue;
        }
        try {
            CommandLine command = tokenize(line);
            if (command.verb == "EXIT" || command.verb == "QUIT") {
                break;
            }
            vector<string> rendered = dispatch(engine, command.verb, command.params);
            for (const string &output : rendered) {
                cout << output << '\n';
            }
        } catch (const CommandError &error) {
            cout << "ERR " << error.code << '\n';
        } catch (const std::exception &) {
            cout << "ERR INTERNAL" << '\n';
        }
    }
    return 0;
}
