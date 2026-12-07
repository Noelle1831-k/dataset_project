#include "common.hpp"
using namespace std;
using namespace engine;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    OperationEngine engine;
    string line;
    while (getline(cin, line)) {
        vector<string> parts = tokenize(line);
        if (parts.empty()) continue;
        Result result;
        try {
            result = engine.execute(parts);
        } catch (...) {
            result = Result{false, {"ERR DOMAIN"}, false};
        }
        for (const string& message : result.lines) cout << message << '\n';
        if (result.stop) break;
    }
    cout.flush();
    return 0;
}
