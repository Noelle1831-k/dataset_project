#include "common.hpp"

using namespace std;
using namespace engine;

namespace {

const char *ROUTES[] = {"REGISTER", "FEED", "ENHANCE", "METRICS",
                        "FILTER", "ROLLBACK", "INSPECT"};

bool routed(const string &command) {
    for (const char *name : ROUTES) {
        if (command == name) {
            return true;
        }
    }
    return false;
}

}  // namespace

int main() {
    Registry registry;
    Journal journal;
    Engine engine(registry, journal);
    string line;
    while (getline(cin, line)) {
        if (split_words(line).empty()) {
            continue;
        }
        Decoded decoded = decode_line(line);
        if (!decoded.error.empty()) {
            cout << "ERR " << decoded.error << "\n";
            continue;
        }
        if (decoded.command == "EXIT") {
            return 0;
        }
        if (!routed(decoded.command)) {
            cout << "ERR UNKNOWN_CMD\n";
            continue;
        }
        Reply reply = engine.handle(decoded.command, decoded.args);
        for (const string &out : reply.lines) {
            cout << out << "\n";
        }
        if (reply.stop) {
            return 0;
        }
    }
    return 0;
}

