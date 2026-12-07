#include "common.hpp"
using namespace std;
using namespace engine;

int main() {
    Registry registry;
    Journal journal;
    OperationEngine engine;
    char buffer[512];
    while (fgets(buffer, sizeof(buffer), stdin) != nullptr) {
        string raw(buffer);
        while (!raw.empty() && (raw.back() == '\n' || raw.back() == '\r')) raw.pop_back();
        Decoded decoded = decode_line(raw);
        if (decoded.blank) continue;
        if (!decoded.error.empty()) {
            printf("ERR %s\n", decoded.error.c_str());
            continue;
        }
        if (decoded.command == "EXIT" || decoded.command == "QUIT") {
            if (!decoded.fields.values.empty()) {
                printf("ERR ARG\n");
                continue;
            }
            return 0;
        }
        vector<string> lines = engine.execute(decoded.command, decoded.fields, registry, journal);
        for (const string& line : lines) printf("%s\n", line.c_str());
    }
    return 0;
}
