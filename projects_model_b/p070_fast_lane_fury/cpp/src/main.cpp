#include "common.hpp"

using namespace std;
using namespace engine;

static void print_lines(ostream& output, const vector<string>& lines) {
    for (const string& line : lines) {
        output << line << '\n';
    }
}

static int run_session(OperationEngine& engine, istream& input, ostream& output) {
    string line;
    int commands = 0;
    while (getline(input, line)) {
        vector<string> lines;
        bool stop = false;
        engine.execute(line, lines, stop);
        print_lines(output, lines);
        commands += 1;
        if (stop) break;
    }
    return commands;
}

int main() {
    ios::sync_with_stdio(false);
    OperationEngine engine;
    run_session(engine, cin, cout);
    return 0;
}
