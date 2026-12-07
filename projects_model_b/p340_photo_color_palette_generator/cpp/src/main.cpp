#include "common.hpp"

using namespace std;
using namespace engine;

namespace {

bool blank(const string &line) {
    for (char c : line) {
        if (!std::isspace(static_cast<unsigned char>(c))) return false;
    }
    return true;
}

} // namespace

int main() {
    ios::sync_with_stdio(false);
    OperationEngine engine;
    string line;
    while (std::getline(std::cin, line)) {
        if (blank(line)) continue;
        try {
            Command command = parse_line(line);
            if (command.verb == "EXIT" || command.verb == "QUIT") break;
            for (const string &row : engine.dispatch(command)) {
                cout << row << '\n';
            }
        } catch (const EngineError &error) {
            cout << "ERR " << status_code(error.status) << '\n';
        } catch (const std::exception &) {
            cout << "ERR BAD_ARG" << '\n';
        }
    }
    return 0;
}
