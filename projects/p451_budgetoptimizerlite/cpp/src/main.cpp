#include "app.hpp"

#include <iostream>

std::vector<std::string> route(Store &st, const std::vector<std::string> &tokens) {
    std::string cmd = tokens[0];
    for (int i = 0; i < static_cast<int>(cmd.size()); i += 1) {
        if (cmd[i] >= 'a' && cmd[i] <= 'z') {
            cmd[i] = static_cast<char>(cmd[i] - 'a' + 'A');
        }
    }
    std::vector<std::string> out;
    if (cmd == "ADD") {
        out.push_back(add_entry(st, tokens));
    } else if (cmd == "SET") {
        out.push_back(set_field(st, tokens));
    } else if (cmd == "DEL") {
        out.push_back(del_entry(st, tokens));
    } else if (cmd == "UNDO") {
        out.push_back(undo(st, tokens));
    } else if (cmd == "LIST") {
        return list_entries(st, tokens);
    } else if (cmd == "RANK") {
        return rank(st, tokens);
    } else if (cmd == "STATS") {
        return stats(st, tokens);
    } else {
        out.push_back("ERR SYNTAX");
    }
    return out;
}

int run_lines(const std::vector<std::string> &lines, std::vector<std::string> &out) {
    Store st;
    for (int i = 0; i < static_cast<int>(lines.size()); i += 1) {
        std::string line = lines[i];
        if (!line.empty() && line[line.size() - 1] == '\r') {
            line.erase(line.size() - 1);
        }
        if (is_blank(line)) {
            continue;
        }
        if (is_comment(line)) {
            continue;
        }
        std::vector<std::string> tokens = tokenize(line);
        std::string head = tokens[0];
        for (int j = 0; j < static_cast<int>(head.size()); j += 1) {
            if (head[j] >= 'a' && head[j] <= 'z') {
                head[j] = static_cast<char>(head[j] - 'a' + 'A');
            }
        }
        if (head == "QUIT" || head == "EOF") {
            break;
        }
        std::vector<std::string> rows = route(st, tokens);
        for (int j = 0; j < static_cast<int>(rows.size()); j += 1) {
            out.push_back(rows[j]);
        }
    }
    return 0;
}

int main() {
    std::vector<std::string> lines;
    std::string line;
    while (std::getline(std::cin, line)) {
        lines.push_back(line);
    }
    std::vector<std::string> out;
    int code = run_lines(lines, out);
    for (int i = 0; i < static_cast<int>(out.size()); i += 1) {
        std::cout << out[i] << "\n";
    }
    return code;
}
