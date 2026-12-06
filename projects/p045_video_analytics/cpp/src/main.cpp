#include "app.hpp"

#include <iostream>

int main() {
    Store st;
    st.next_sid = 1;
    std::string line;
    while (std::getline(std::cin, line)) {
        if (is_blank_line(line)) {
            continue;
        }
        std::vector<std::string> tokens = tokenize(line);
        if (tokens.empty()) {
            continue;
        }
        if (tokens[0] == "QUIT") {
            break;
        }
        std::string out;
        bool handled = dispatch_mutation(st, tokens, out);
        if (!handled) {
            if (tokens[0] == "LIST") {
                out = handle_list(st, tokens);
            } else if (tokens[0] == "RANK") {
                out = handle_rank(st, tokens);
            } else if (tokens[0] == "STATS") {
                out = handle_stats(st, tokens);
            } else {
                out = "ERR CMD";
            }
        }
        if (!out.empty()) {
            std::cout << out << "\n";
        }
    }
    return 0;
}
