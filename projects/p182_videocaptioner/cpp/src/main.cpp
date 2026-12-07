#include "app.hpp"

static std::vector<std::string> dispatch(Store &st, const std::string &cmd,
                                         const std::string &rest) {
    if (cmd == "VIDEO") {
        return handle_video(st, rest);
    }
    if (cmd == "CAP") {
        return handle_cap(st, rest);
    }
    if (cmd == "DROP") {
        return handle_drop(st, rest);
    }
    if (cmd == "STYLE") {
        return handle_style(st, rest);
    }
    if (cmd == "LIST") {
        return handle_list(st, rest);
    }
    if (cmd == "FIND") {
        return handle_find(st, rest);
    }
    if (cmd == "RANK") {
        return handle_rank(st, rest);
    }
    if (cmd == "STATS") {
        return handle_stats(st, rest);
    }
    if (cmd == "EXPORT") {
        return handle_export(st, rest);
    }
    if (cmd == "UNDO") {
        return handle_undo(st);
    }
    std::vector<std::string> bad;
    bad.push_back("ERR CMD");
    return bad;
}

int main() {
    Store st = new_store();
    std::string raw;
    while (std::getline(std::cin, raw)) {
        std::string line = trim_line(raw);
        if (is_blank(line)) {
            continue;
        }
        std::vector<std::string> words = split_tokens(line);
        std::string first = words[0];
        std::string cmd = first;
        std::transform(cmd.begin(), cmd.end(), cmd.begin(),
                       [](unsigned char ch) { return static_cast<char>(std::toupper(ch)); });
        if (cmd == "QUIT") {
            break;
        }
        std::string rest = trim_line(line.substr(first.size()));
        std::vector<std::string> lines = dispatch(st, cmd, rest);
        for (int index = 0; index < static_cast<int>(lines.size()); index += 1) {
            std::cout << lines[index] << "\n";
        }
    }
    return 0;
}
