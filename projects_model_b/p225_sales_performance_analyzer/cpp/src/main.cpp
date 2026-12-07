#include "common.hpp"

using namespace std;
using namespace engine;

namespace {

vector<string> dispatch(OperationEngine &engine, const string &line, bool &stop) {
    stop = false;
    vector<string> tokens = lex_tokenize(line);
    if (tokens.empty()) {
        return vector<string>();
    }
    pair<string, vector<string>> split = lex_split(tokens);
    const string &verb = split.first;
    if (verb == "EXIT" || verb == "QUIT") {
        stop = true;
        return vector<string>();
    }
    Fields fields = lex_fields(split.second);
    if (verb == "REGISTER") {
        return ops_register(engine, fields);
    }
    if (verb == "CLOSE") {
        return engine.close_deal(fields);
    }
    if (verb == "REFUND") {
        return engine.refund_deal(fields);
    }
    if (verb == "INSPECT") {
        return engine.inspect_deal(fields);
    }
    if (verb == "FILTER") {
        return met_selection(srch_select(engine.registry(), fields));
    }
    if (verb == "LEADERBOARD") {
        return met_leaderboard(srch_leaderboard(engine.registry(), fields));
    }
    if (verb == "REPORT") {
        lex_require(fields, vector<string>());
        return met_report(engine.registry());
    }
    if (verb == "ROLLBACK") {
        return engine.rollback_deals(fields);
    }
    throw Err("ERR SYNTAX");
}

}  // namespace

int engine::run_cli() {
    ios::sync_with_stdio(false);
    Registry registry;
    JournalLog journal;
    reg_init(registry);
    jrn_init(journal);
    OperationEngine engine(registry, journal);
    string line;
    while (getline(cin, line)) {
        bool stop = false;
        try {
            vector<string> lines = dispatch(engine, line, stop);
            if (stop) {
                return 0;
            }
            for (const string &out : lines) {
                cout << out << '\n';
            }
        } catch (const Err &error) {
            cout << error.code << '\n';
        }
    }
    return 0;
}

int main(void) {
    return run_cli();
}
