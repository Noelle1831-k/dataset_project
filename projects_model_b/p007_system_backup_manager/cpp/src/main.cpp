#include "common.hpp"

using namespace std;
using namespace engine;

namespace {

string trim_copy(const string &line) {
    size_t begin = 0;
    size_t end = line.size();
    while (begin < end && isspace(static_cast<unsigned char>(line[begin])) != 0) {
        begin += 1;
    }
    while (end > begin && isspace(static_cast<unsigned char>(line[end - 1])) != 0) {
        end -= 1;
    }
    return line.substr(begin, end - begin);
}

vector<string> dispatch(OperationEngine &engine, const string &verb,
                        const vector<string> &raw) {
    if (verb == "REGISTER") {
        return {engine.handle_register(split_args(raw))};
    }
    if (verb == "UPDATE") {
        return {engine.handle_update(split_args(raw))};
    }
    if (verb == "REMOVE") {
        return {engine.handle_remove(split_args(raw))};
    }
    if (verb == "RESTORE") {
        return {engine.handle_restore(split_args(raw))};
    }
    if (verb == "ROLLBACK") {
        return {engine.handle_rollback(split_args(raw))};
    }
    if (verb == "FILTER") {
        FilterCriteria criteria = parse_filter(split_args(raw));
        return render_rows(select_rows(engine.registry->all_items(), criteria));
    }
    if (verb == "REPORT") {
        Args args = split_args(raw);
        if (!args.empty()) {
            throw CliError("UNKNOWN_ARG");
        }
        return {render_report(compute_metrics(engine.registry->all_items()))};
    }
    throw CliError("UNKNOWN_CMD");
}

}  // namespace

int main() {
    Registry registry;
    Journal journal;
    OperationEngine engine{&registry, &journal};
    string line;
    while (getline(cin, line)) {
        string stripped = trim_copy(line);
        if (stripped.empty()) {
            continue;
        }
        Token token = tokenize(stripped);
        if (token.verb == "EXIT" || token.verb == "QUIT") {
            break;
        }
        try {
            vector<string> output = dispatch(engine, token.verb, token.raw);
            for (const string &row : output) {
                cout << row << '\n';
            }
        } catch (const CliError &error) {
            cout << "ERR " << error.code << '\n';
        }
    }
    return 0;
}
