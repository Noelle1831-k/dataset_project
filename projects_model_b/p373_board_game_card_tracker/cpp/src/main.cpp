#include "common.hpp"

using namespace std;
using namespace engine;

namespace {
string upperAscii(string text) {
    for (char &ch : text) {
        ch = static_cast<char>(toupper(static_cast<unsigned char>(ch)));
    }
    return text;
}
}  // namespace

Response engine::route(OperationEngine &engine, const vector<string> &tokens) {
    string command = upperAscii(tokens[0]);
    vector<string> args(tokens.begin() + 1, tokens.end());
    if (command == "QUIT" || command == "EXIT") {
        return Response{{}, true};
    }
    if (command == "REGISTER") {
        return Response{engine.addCard(args), false};
    }
    if (command == "UPDATE") {
        return Response{engine.updateCard(args), false};
    }
    if (command == "REMOVE") {
        return Response{engine.removeCard(args), false};
    }
    if (command == "ROLLBACK") {
        return Response{engine.rollback(args), false};
    }
    if (command == "SEARCH") {
        return Response{searchCards(engine.repository(), parseSearch(args)), false};
    }
    if (command == "REPORT") {
        if (!args.empty()) {
            throw Failure{"SYNTAX"};
        }
        return Response{reportLines(engine.repository(), engine.tick()), false};
    }
    throw Failure{"UNKNOWN"};
}

int engine::run(istream &input, ostream &output) {
    Registry repository;
    Journal journal;
    OperationEngine engine(repository, journal);
    string line;
    while (getline(input, line)) {
        vector<string> tokens = splitLine(line);
        if (tokens.empty()) {
            continue;
        }
        try {
            Response response = route(engine, tokens);
            for (const string &text : response.lines) {
                output << text << '\n';
            }
            if (response.stop) {
                return 0;
            }
        } catch (const Failure &failure) {
            output << "ERR " << failure.code << '\n';
        } catch (const exception &) {
            output << "ERR STATE\n";
        }
    }
    return 0;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    return engine::run(cin, cout);
}
