#include "app.hpp"

#include <iostream>

namespace app {

void dispatch(Store& st, History& hist, const Tokens& tk, Lines& out, bool& quit) {
    quit = false;
    std::string cmd = tk[0];
    if (cmd == "ADD") {
        cmd_add(st, hist, tk, out);
    } else if (cmd == "UPDATE") {
        cmd_update(st, hist, tk, out);
    } else if (cmd == "DEL") {
        cmd_del(st, hist, tk, out);
    } else if (cmd == "APPROVE") {
        cmd_approve(st, hist, tk, out);
    } else if (cmd == "REJECT") {
        cmd_reject(st, hist, tk, out);
    } else if (cmd == "SETLIMIT") {
        cmd_setlimit(st, hist, tk, out);
    } else if (cmd == "GET") {
        cmd_get(st, tk, out);
    } else if (cmd == "LIST") {
        cmd_list(st, tk, out);
    } else if (cmd == "STATUS") {
        cmd_status(st, tk, out);
    } else if (cmd == "BALANCE") {
        cmd_balance(st, tk, out);
    } else if (cmd == "TOP") {
        cmd_top(st, tk, out);
    } else if (cmd == "STATS") {
        cmd_stats(st, tk, out);
    } else if (cmd == "WINDOW") {
        cmd_window(st, tk, out);
    } else if (cmd == "HISTORY") {
        cmd_history(st, hist, tk, out);
    } else if (cmd == "UNDO") {
        apply_undo(st, hist, tk, out);
    } else if (cmd == "QUIT" || cmd == "EOF") {
        quit = true;
    } else {
        out.push_back("ERR CMD");
    }
}

Lines run_stream(const std::string& text) {
    Store st;
    History hist;
    Lines out;
    std::size_t pos = 0;
    while (pos <= text.size()) {
        std::size_t stop = text.find('\n', pos);
        if (stop == std::string::npos) {
            stop = text.size();
        }
        std::string line = text.substr(pos, stop - pos);
        pos = stop + 1;
        Tokens tk = tokenize(line);
        if (tk.empty()) {
            if (stop == text.size()) {
                break;
            }
            continue;
        }
        bool quit = false;
        dispatch(st, hist, tk, out, quit);
        if (quit) {
            break;
        }
        if (stop == text.size()) {
            break;
        }
    }
    return out;
}

}  // namespace app

int main() {
    std::ios::sync_with_stdio(false);
    std::string text;
    std::string line;
    while (std::getline(std::cin, line)) {
        text += line;
        text += '\n';
    }
    app::Lines out = app::run_stream(text);
    for (std::size_t i = 0; i < out.size(); i += 1) {
        std::cout << out[i] << "\n";
    }
    return 0;
}
