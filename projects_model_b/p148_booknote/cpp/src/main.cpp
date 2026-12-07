#include "common.hpp"

using namespace std;
using namespace engine;

int main(void) {
    Registry registry;
    Journal journal;
    OperationEngine operations(registry, journal);
    string raw;
    while (getline(cin, raw)) {
        try {
            ParsedLine parsed = lex_parse(raw);
            if (parsed.blank) continue;
            check(parsed.status);
            vector<string> lines;
            bool stop = false;
            if (parsed.command == "REGISTER") lines = operations.register_book(parsed.args);
            else if (parsed.command == "NOTE") lines = operations.add_note(parsed.args);
            else if (parsed.command == "UPDATE") lines = operations.update(parsed.args);
            else if (parsed.command == "REMOVE") lines = operations.remove(parsed.args);
            else if (parsed.command == "SEARCH") lines = srch::search_notes(registry, parsed.args);
            else if (parsed.command == "REPORT") lines = met::report(registry, parsed.args);
            else if (parsed.command == "ROLLBACK") lines = operations.rollback(parsed.args);
            else if (parsed.command == "EXIT" || parsed.command == "QUIT") stop = true;
            else throw Status::UnknownCommand;
            for (const string& line : lines) cout << line << '\n';
            if (stop) break;
        } catch (Status status) {
            cout << "ERR " << status_text(status) << '\n';
        } catch (...) {
            cout << "ERR SYNTAX\n";
        }
    }
    return 0;
}
