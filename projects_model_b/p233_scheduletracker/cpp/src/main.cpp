#include "common.hpp"
#include <cctype>
#include <iostream>

using namespace std;
using namespace engine;

namespace {

string upper_copy(const string &text) {
    string result = text;
    for (char &ch : result) {
        ch = static_cast<char>(std::toupper(static_cast<unsigned char>(ch)));
    }
    return result;
}

vector<string> one_line(const string &line) { return vector<string>{line}; }

vector<string> handle_filter(Registry &registry, const vector<string> &args) {
    if (args.size() != 3U) {
        return one_line("ERR SYNTAX");
    }
    i64 start = 0, end = 0, priority = 0;
    if (!lexer::parse_int(args[0], start) || !lexer::parse_int(args[1], end) ||
        !lexer::parse_int(args[2], priority)) {
        return one_line("ERR ARG");
    }
    if (!lexer::valid_window(start, end) || !lexer::valid_priority(priority)) {
        return one_line("ERR RANGE");
    }
    return search::render_filter(search::filter_tasks(registry.all(), start, end, priority));
}

vector<string> handle_leaderboard(Registry &registry, const vector<string> &args) {
    if (args.size() != 1U) {
        return one_line("ERR SYNTAX");
    }
    i64 limit = 0;
    if (!lexer::parse_int(args[0], limit)) {
        return one_line("ERR ARG");
    }
    if (!lexer::valid_limit(limit)) {
        return one_line("ERR RANGE");
    }
    return search::render_leaderboard(search::leaderboard(registry.all(), limit));
}

vector<string> handle_execute(const vector<string> &tokens, Registry &registry,
                              Journal &journal, bool &stop) {
    string command = upper_copy(tokens[0]);
    vector<string> args(tokens.begin() + 1, tokens.end());
    stop = false;
    if (command == "EXIT" || command == "QUIT") {
        stop = true;
        return vector<string>();
    }
    if (command == "REGISTER") return ops::register_task(registry, journal, args);
    if (command == "UPDATE") return ops::update_task(registry, journal, args);
    if (command == "REMOVE") return ops::remove_task(registry, journal, args);
    if (command == "ROLLBACK") return ops::rollback(registry, journal, args);
    if (command == "FILTER") return handle_filter(registry, args);
    if (command == "REPORT" && args.empty()) {
        return one_line(metrics::render_report(registry));
    }
    if (command == "LEADERBOARD") return handle_leaderboard(registry, args);
    return one_line("ERR SYNTAX");
}

void run() {
    Registry registry;
    Journal journal;
    string line;
    while (std::getline(std::cin, line)) {
        vector<string> tokens = lexer::split_line(line);
        if (tokens.empty()) {
            continue;
        }
        bool stop = false;
        vector<string> lines = handle_execute(tokens, registry, journal, stop);
        for (const string &output : lines) {
            std::cout << output << '\n';
        }
        if (stop) {
            break;
        }
    }
}

} // namespace

int main() {
    run();
    return 0;
}
