#include "common.hpp"

#include <iostream>
#include <string>

int main() {
    using namespace engine;
    std::ios::sync_with_stdio(false);
    Registry registry;
    JournalLog journal;
    Engine engine(registry, journal);
    std::string line;
    while (std::getline(std::cin, line)) {
        const std::vector<std::string> tokens = tokenize(line);
        if (tokens.empty()) {
            continue;
        }
        bool stop = false;
        try {
            const std::string head = decode_command(tokens[0]);
            stop = head == "EXIT" || head == "QUIT";
        } catch (const ProtocolError&) {
            stop = false;
        }
        if (stop) {
            break;
        }
        const Reply reply = engine.run(line);
        if (reply.status == "OK" || reply.status == "EMPTY") {
            for (const std::string& out : reply.lines) {
                std::cout << out << '\n';
            }
        } else {
            std::cout << "ERR " << reply.status << '\n';
        }
    }
    return 0;
}
