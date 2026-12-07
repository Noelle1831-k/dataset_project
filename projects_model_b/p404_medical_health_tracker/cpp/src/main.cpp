#include "common.hpp"

namespace engine {
using namespace std;

namespace {

string trimmed_line(const string &line) {
    size_t begin = 0;
    size_t end = line.size();
    while (begin < end && isspace(static_cast<unsigned char>(line[begin]))) {
        begin += 1;
    }
    while (end > begin && isspace(static_cast<unsigned char>(line[end - 1]))) {
        end -= 1;
    }
    return line.substr(begin, end - begin);
}

}  // namespace

int run_cli() {
    Registry registry;
    JournalLog journal(registry);
    OperationEngine engine(registry, journal);
    string raw;
    while (getline(cin, raw)) {
        string line = trimmed_line(raw);
        if (line.empty()) {
            continue;
        }
        ParsedLine parsed;
        Status err = parse_line(line, parsed);
        if (err != Status::Ok) {
            cout << status_text(err) << '\n';
            continue;
        }
        if (parsed.command == "EXIT" || parsed.command == "QUIT") {
            if (!parsed.fields.empty()) {
                cout << status_text(Status::BadArg) << '\n';
                continue;
            }
            break;
        }
        vector<string> lines = engine.handle(parsed);
        for (const string &output : lines) {
            cout << output << '\n';
        }
    }
    return 0;
}

}  // namespace engine

int main() {
    return engine::run_cli();
}
