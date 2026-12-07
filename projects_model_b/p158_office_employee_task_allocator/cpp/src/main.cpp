#include "common.hpp"

namespace engine {
using namespace std;

namespace {

vector<string> dispatch(const string &verb, const Fields &fields, Registry &registry,
                        Journal &journal, Operations &operations) {
    if (verb == "REGISTER") {
        return operations.registerEmployee(fields);
    }
    if (verb == "ADD") {
        return operations.addTask(fields);
    }
    if (verb == "ASSIGN") {
        return operations.assignTask(fields);
    }
    if (verb == "AUTO") {
        return operations.autoSchedule(fields);
    }
    if (verb == "PROGRESS") {
        return operations.progressTask(fields);
    }
    if (verb == "REMOVE") {
        return operations.removeEntity(fields);
    }
    if (verb == "FILTER") {
        return filterTasks(fields, registry);
    }
    if (verb == "REPORT") {
        checkKeys(fields, {});
        return buildReport(registry);
    }
    if (verb == "ROLLBACK") {
        checkKeys(fields, {"n"});
        const i64 requested = requireInt(fields, "n", 0, 1000);
        const i64 undone = journal.rollback(requested);
        return {"OK ROLLBACK undone=" + to_string(undone) +
                " depth=" + to_string(journal.depth())};
    }
    fail("UNKNOWN_CMD");
}

}  // namespace

int run(istream &input, ostream &output) {
    Registry registry;
    Journal journal(registry);
    Operations operations(registry, journal);
    string raw;
    while (getline(input, raw)) {
        const size_t first = raw.find_first_not_of(" \t\r\n");
        if (first == string::npos) {
            continue;
        }
        const size_t last = raw.find_last_not_of(" \t\r\n");
        const string line = raw.substr(first, last - first + 1);
        const vector<string> tokens = tokenize(line);
        string verb = tokens[0];
        transform(verb.begin(), verb.end(), verb.begin(),
                  [](unsigned char ch) { return static_cast<char>(toupper(ch)); });
        if (verb == "EXIT" || verb == "QUIT") {
            break;
        }
        try {
            const vector<string> rest(tokens.begin() + 1, tokens.end());
            const Fields fields = parseFields(rest);
            const vector<string> lines =
                dispatch(verb, fields, registry, journal, operations);
            for (const string &out : lines) {
                output << out << "\n";
            }
        } catch (const CliError &error) {
            output << "ERR " << error.code << "\n";
        } catch (const exception &) {
            output << "ERR BAD_ARG\n";
        }
    }
    return 0;
}

}  // namespace engine

int main() {
    return engine::run(std::cin, std::cout);
}
