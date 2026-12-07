#include "app.hpp"

#include <iostream>
#include <string>
#include <vector>

using namespace std;

static string dispatch(const vector<string> &tokens, App &app) {
    const string &verb = tokens[0];
    if (verb == "ENV") {
        if (tokens.size() < 2) {
            throw ParseError("SYNTAX");
        }
        vector<string> tail(tokens.begin() + 2, tokens.end());
        if (tokens[1] == "CREATE") {
            return handle_env_create(tail, app);
        }
        if (tokens[1] == "DELETE") {
            return handle_env_delete(tail, app);
        }
        if (tokens[1] == "SHOW") {
            return handle_env_show(tail, app);
        }
        throw ParseError("UNKNOWN");
    }
    if (verb == "BODY") {
        if (tokens.size() < 2) {
            throw ParseError("SYNTAX");
        }
        vector<string> tail(tokens.begin() + 2, tokens.end());
        return handle_body(tail, app, tokens[1]);
    }
    vector<string> tail(tokens.begin() + 1, tokens.end());
    if (verb == "STEP") {
        return handle_step(tail, app);
    }
    if (verb == "QUERY") {
        if (tokens.size() < 2) {
            throw ParseError("SYNTAX");
        }
        vector<string> args(tokens.begin() + 2, tokens.end());
        return handle_query(args, app, tokens[1]);
    }
    if (verb == "RANK") {
        return handle_rank(tail, app);
    }
    if (verb == "STATS") {
        return handle_stats(tail, app);
    }
    if (verb == "UNDO") {
        return handle_undo(tail, app);
    }
    throw ParseError("UNKNOWN");
}

int main(void) {
    App app;
    string line;
    while (getline(cin, line)) {
        vector<string> tokens = split_tokens(line);
        if (tokens.empty()) {
            continue;
        }
        if (tokens[0] == "QUIT") {
            break;
        }
        try {
            string result = dispatch(tokens, app);
            cout << result << "\n";
        } catch (const ParseError &error) {
            cout << "ERR " << error.code << "\n";
        } catch (const exception &) {
            cout << "ERR INTERNAL\n";
        }
    }
    return 0;
}
