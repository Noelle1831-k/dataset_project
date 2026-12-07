#include "common.hpp"

#include <cctype>

namespace engine {

using namespace std;

vector<string> Router::dispatch(const string &line) {
    ParsedLine parsed = tokenize(line);
    FieldMap values = field_map(parsed.fields);
    if (engine_.handles(parsed.command)) {
        return engine_.execute(parsed.command, values);
    }
    vector<Experience> entries = engine_.registry().entries();
    if (parsed.command == "FILTER") {
        return render_filter(entries, values);
    }
    if (parsed.command == "LEADERBOARD") {
        return render_leaderboard(entries, values);
    }
    if (parsed.command == "REPORT") {
        if (values.size() > 0) {
            throw Fault("EXTRA_ARG");
        }
        return render_report(entries);
    }
    throw Fault("UNKNOWN_CMD");
}

OperationEngine &Router::engine() {
    return engine_;
}

}  // namespace engine

int main() {
    using namespace engine;
    using namespace std;
    string line;
    Router router;
    while (getline(cin, line)) {
        size_t start = line.find_first_not_of(" \t\r\n");
        if (start == string::npos) {
            continue;
        }
        istringstream head(line.substr(start));
        string first;
        head >> first;
        string upper = first;
        transform(upper.begin(), upper.end(), upper.begin(),
                  [](unsigned char ch) { return static_cast<char>(toupper(ch)); });
        if (upper == "EXIT" || upper == "QUIT") {
            break;
        }
        try {
            for (const string &out : router.dispatch(line)) {
                cout << out << '\n';
            }
        } catch (const Fault &fault) {
            cout << "ERR " << fault.code << '\n';
        }
    }
    return 0;
}
