#include "common.hpp"

using namespace std;
using namespace engine;

namespace {
string trim(const string& text) {
    size_t begin = 0;
    size_t end = text.size();
    while (begin < end) {
        char ch = text[begin];
        if (ch != ' ' && ch != '\t' && ch != '\r' && ch != '\n' && ch != '\f' && ch != '\v') {
            break;
        }
        begin += 1;
    }
    while (end > begin) {
        char ch = text[end - 1];
        if (ch != ' ' && ch != '\t' && ch != '\r' && ch != '\n' && ch != '\f' && ch != '\v') {
            break;
        }
        end -= 1;
    }
    return text.substr(begin, end - begin);
}

vector<string> dispatch(const string& command, const Options& opts,
                        Operations& engine, Search& search, Metrics& metrics) {
    if (command == "REGISTER") {
        return {engine.registerPlayer(opts)};
    }
    if (command == "ACT") {
        return {engine.act(opts)};
    }
    if (command == "UPGRADE") {
        return {engine.upgrade(opts)};
    }
    if (command == "ROLLBACK") {
        return {engine.rollback(opts)};
    }
    if (command == "FILTER") {
        return search.filtered(opts);
    }
    if (command == "LEADERBOARD") {
        return search.leaderboard(opts);
    }
    if (command == "REPORT") {
        ensureOptions(opts, {});
        return {metrics.report(engine.tick)};
    }
    throw CommandError("SYNTAX");
}
}  // namespace

int main() {
    Registry registry;
    Journal journal;
    Operations engine(registry, journal);
    Search search(registry);
    Metrics metrics(registry);

    string raw;
    while (getline(cin, raw)) {
        string line = trim(raw);
        if (line.empty()) {
            continue;
        }
        try {
            ParsedLine parsed = parseLine(line);
            if (parsed.blank) {
                continue;
            }
            if (parsed.command == "EXIT" || parsed.command == "QUIT") {
                ensureOptions(parsed.opts, {});
                break;
            }
            vector<string> lines = dispatch(parsed.command, parsed.opts, engine, search, metrics);
            for (const string& output : lines) {
                cout << output << '\n';
            }
        } catch (const CommandError& error) {
            cout << "ERR " << error.code << '\n';
        }
    }
    return 0;
}
