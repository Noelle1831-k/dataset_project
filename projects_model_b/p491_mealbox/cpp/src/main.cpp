#include "common.hpp"

namespace engine {

vector<string> dispatch(const vector<string>& tokens, OperationEngine& engine) {
    const string& command = tokens[0];
    if (command == "REGISTER") {
        expect_count(tokens, 4);
        return engine.register_user(parse_code(tokens[1]), parse_plan(tokens[2]), parse_bounded_int(tokens[3], 10000, 99999));
    }
    if (command == "CATALOG") {
        expect_count(tokens, 6);
        return engine.catalog(parse_code(tokens[1]), parse_code(tokens[2]),
                              parse_bounded_int(tokens[3], 100, 10000),
                              parse_bounded_int(tokens[4], 5, 120),
                              parse_bounded_int(tokens[5], 1, 127));
    }
    if (command == "SELECT") {
        expect_count(tokens, 4);
        return engine.select(parse_code(tokens[1]), parse_code(tokens[2]), parse_qty(tokens[3]));
    }
    if (command == "CANCEL") {
        expect_count(tokens, 3);
        return engine.cancel(parse_code(tokens[1]), parse_code(tokens[2]));
    }
    if (command == "SCHEDULE") {
        expect_count(tokens, 4);
        return engine.schedule(parse_code(tokens[1]), parse_bounded_int(tokens[2], 0, 6),
                               parse_bounded_int(tokens[3], 0, 3));
    }
    if (command == "LEADERBOARD") {
        expect_count(tokens, 2);
        return leaderboard(engine.registry, parse_bounded_int(tokens[1], 1, 5));
    }
    if (command == "ROLLBACK") {
        expect_count(tokens, 2);
        return engine.rollback(parse_code(tokens[1]));
    }
    throw DomainError{Status::Syntax};
}

}  // namespace engine

int main() {
    using namespace engine;
    ios::sync_with_stdio(false);
    Registry registry;
    JournalLog journal;
    OperationEngine engine(registry, journal);
    string raw;
    while (getline(cin, raw)) {
        if (!raw.empty() && raw.back() == '\r') {
            raw.pop_back();
        }
        size_t first = 0;
        while (first < raw.size() && isspace(static_cast<unsigned char>(raw[first])) != 0) {
            ++first;
        }
        if (first == raw.size()) {
            continue;
        }
        size_t last = raw.size() - 1;
        while (last > first && isspace(static_cast<unsigned char>(raw[last])) != 0) {
            --last;
        }
        string line = raw.substr(first, last - first + 1);
        try {
            vector<string> tokens = tokenize(line);
            if (tokens[0] == "EXIT" || tokens[0] == "QUIT") {
                break;
            }
            vector<string> output = dispatch(tokens, engine);
            for (const string& entry : output) {
                cout << entry << '\n';
            }
        } catch (const DomainError& error) {
            cout << "ERR " << status_code(error.status) << '\n';
        }
    }
    return 0;
}
