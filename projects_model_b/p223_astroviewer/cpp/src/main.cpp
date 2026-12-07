#include "common.hpp"

using namespace std;
using namespace engine;

struct Session {
    reg::Registry registry;
    jrn::Journal journal;
    Session() : registry(CAPACITY), journal(registry) {}
};

typedef vector<string> (*Handler)(Session &, const vector<string> &);

static vector<string> route_register(Session &session, const vector<string> &args) {
    return ops::do_register(session.registry, session.journal, args);
}

static vector<string> route_update(Session &session, const vector<string> &args) {
    return ops::do_update(session.registry, session.journal, args);
}

static vector<string> route_remove(Session &session, const vector<string> &args) {
    return ops::do_remove(session.registry, session.journal, args);
}

static vector<string> route_rollback(Session &session, const vector<string> &args) {
    return ops::do_rollback(session.journal, args);
}

static vector<string> route_filter(Session &session, const vector<string> &args) {
    return srch::run_filter(session.registry, args);
}

static vector<string> route_top(Session &session, const vector<string> &args) {
    return srch::run_top(session.registry, args);
}

static vector<string> route_report(Session &session, const vector<string> &args) {
    return met::run_report(session.registry, args);
}

static const map<string, Handler> &routes() {
    static const map<string, Handler> table = {
        {"REGISTER", route_register},
        {"UPDATE", route_update},
        {"REMOVE", route_remove},
        {"ROLLBACK", route_rollback},
        {"FILTER", route_filter},
        {"TOP", route_top},
        {"REPORT", route_report},
    };
    return table;
}

static pair<vector<string>, bool> dispatch(Session &session, const vector<string> &tokens) {
    string verb = to_upper(tokens[0]);
    vector<string> args(tokens.begin() + 1, tokens.end());
    if (verb == "EXIT" || verb == "QUIT") {
        return make_pair(vector<string>(), true);
    }
    map<string, Handler>::const_iterator it = routes().find(verb);
    if (it == routes().end()) {
        fail("UNKNOWN_CMD");
    }
    return make_pair(it->second(session, args), false);
}

int main(void) {
    ios::sync_with_stdio(false);
    Session session;
    string line;
    while (getline(cin, line)) {
        try {
            vector<string> tokens = lex::tokenize(line);
            if (tokens.empty()) {
                continue;
            }
            pair<vector<string>, bool> outcome = dispatch(session, tokens);
            for (size_t i = 0; i < outcome.first.size(); ++i) {
                cout << outcome.first[i] << '\n';
            }
            if (outcome.second) {
                break;
            }
        } catch (const Fault &fault) {
            cout << "ERR " << fault.code << '\n';
        } catch (...) {
            cout << "ERR SYNTAX\n";
        }
    }
    return 0;
}
