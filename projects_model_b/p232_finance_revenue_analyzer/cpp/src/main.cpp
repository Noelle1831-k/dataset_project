#include "common.hpp"
#include <cctype>
using namespace std;
using namespace engine;

namespace {
string trim_copy(const string& input) {
    size_t begin = 0;
    size_t end = input.size();
    while (begin < end && isspace(static_cast<unsigned char>(input[begin]))) ++begin;
    while (end > begin && isspace(static_cast<unsigned char>(input[end - 1]))) --end;
    return input.substr(begin, end - begin);
}
}

int main(void) {
    Registry registry;
    OperationEngine operation(registry);
    string line;
    while (getline(cin, line)) {
        string clean = trim_copy(line);
        if (clean.empty()) continue;
        try {
            Command command = lex_parse(clean);
            if (command.name == "EXIT" || command.name == "QUIT") {
                lex_check(command.args, {}, {});
                break;
            }
            vector<string> output = operation.execute(command);
            for (const string& row : output) cout << row << '\n';
        } catch (const CliError& error) {
            cout << "ERR " << status_code(error.status) << '\n';
        } catch (...) {
            cout << "ERR ARG\n";
        }
    }
    return 0;
}
