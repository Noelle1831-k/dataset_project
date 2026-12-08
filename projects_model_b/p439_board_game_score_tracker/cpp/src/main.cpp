#include "common.hpp"

using namespace std;

namespace engine {

static int run_session(istream& in, ostream& out) {
    Registry registry;
    Journal journal;
    OperationEngine operations(registry, journal);
    string raw;
    while (getline(in, raw)) {
        vector<string> tokens = lex_line(raw);
        if (tokens.empty()) {
            continue;
        }
        string verb = tokens[0];
        for (char& ch : verb) {
            ch = static_cast<char>(toupper(static_cast<unsigned char>(ch)));
        }
        if (verb == "EXIT" || verb == "QUIT") {
            out << "BYE\n";
            return 0;
        }
        try {
            vector<string> lines;
            bool handled = true;
            if (verb == "REGISTER") {
                lines = operations.register_player(tokens);
            } else if (verb == "UPDATE") {
                lines = operations.update(tokens);
            } else if (verb == "REMOVE") {
                lines = operations.remove_player(tokens);
            } else if (verb == "ROLLBACK") {
                lines = operations.rollback(tokens);
            } else if (verb == "FILTER") {
                lines = filter_players(registry, tokens);
            } else if (verb == "LEADERBOARD") {
                lines = leaderboard(registry, tokens);
            } else if (verb == "REPORT") {
                lines = report_game(registry, tokens);
            } else {
                handled = false;
            }
            if (!handled) {
                throw LexError{"SYNTAX", "unknown_command", tokens[0]};
            }
            for (const string& line : lines) {
                out << line << "\n";
            }
        } catch (const LexError& error) {
            out << render_error(error) << "\n";
        }
    }
    return 0;
}

}  // namespace engine

int main() {
    return engine::run_session(std::cin, std::cout);
}
