#include "common.hpp"
using namespace std;
using namespace engine;

namespace {
vector<string> main_fail(const string &code) {
    return vector<string>{"ERR " + code};
}
}  // namespace

vector<string> engine::rollback_command(
    Journal &journal, Repository &repository,
    const map<string, string> &pairs) {
    string code;
    if (check_schema(pairs, {"n"}, {}, code) != Status::Ok) {
        return main_fail(code);
    }
    IntResult steps = decode_int(pairs.at("n"), 1, 1000);
    if (steps.status != Status::Ok) {
        return main_fail("ARG");
    }
    if (journal.depth() == 0) {
        return main_fail("EMPTY");
    }
    int applied = journal.rollback(static_cast<int>(steps.value), repository);
    return {"OK ROLLBACK applied=" + to_string(applied)
        + " seq=" + to_string(journal.sequence())};
}

vector<string> engine::dispatch(
    const string &command, const map<string, string> &pairs,
    Repository &repository, OperationEngine &engine, Journal &journal) {
    if (command == "REGISTER") {
        return engine.register_command(pairs);
    }
    if (command == "ADD_DISH") {
        return engine.add_dish_command(pairs);
    }
    if (command == "BUILD") {
        return engine.build_command(pairs);
    }
    if (command == "UPDATE") {
        return engine.update_command(pairs);
    }
    if (command == "SEARCH") {
        return search_command(repository, pairs);
    }
    if (command == "REPORT") {
        return report_command(repository, pairs);
    }
    if (command == "ROLLBACK") {
        return rollback_command(journal, repository, pairs);
    }
    return main_fail("UNKNOWN");
}

void engine::run(istream &input) {
    Repository repository;
    Journal journal;
    OperationEngine operations(repository, journal);
    string raw;
    while (getline(input, raw)) {
        istringstream header(raw);
        string head;
        if (header >> head) {
            transform(head.begin(), head.end(), head.begin(),
                [](unsigned char ch) { return static_cast<char>(toupper(ch)); });
            if (head == "EXIT" || head == "QUIT") {
                break;
            }
        }
        ParsedLine parsed = tokenize_line(raw);
        if (parsed.syntax) {
            cout << "ERR SYNTAX\n";
            continue;
        }
        if (parsed.empty) {
            continue;
        }
        for (const string &line : dispatch(parsed.command, parsed.pairs,
                                           repository, operations, journal)) {
            cout << line << '\n';
        }
    }
}

int main() {
    engine::run(cin);
    return 0;
}
