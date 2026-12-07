#include "app.hpp"

std::string upperCopy(const std::string &text) {
    std::string result = text;
    for (char &ch : result) {
        ch = static_cast<char>(std::toupper(static_cast<unsigned char>(ch)));
    }
    return result;
}

bool tokenize(const std::string &line, std::vector<std::string> &tokens) {
    tokens.clear();
    std::istringstream stream(line);
    std::string token;
    while (stream >> token) {
        tokens.push_back(token);
    }
    return !tokens.empty();
}

bool parseUint(const std::string &text, int &value) {
    if (text.empty()) {
        return false;
    }
    int64_t total = 0;
    for (char ch : text) {
        if (!std::isdigit(static_cast<unsigned char>(ch))) {
            return false;
        }
        total = total * 10 + (ch - '0');
        if (total > 2147483647LL) {
            return false;
        }
    }
    value = static_cast<int>(total);
    return true;
}

void parseCommand(const std::string &line, std::string &command,
                  std::vector<std::string> &args) {
    std::vector<std::string> tokens;
    tokenize(line, tokens);
    if (tokens.empty()) {
        command.clear();
        args.clear();
        return;
    }
    command = upperCopy(tokens[0]);
    args.assign(tokens.begin() + 1, tokens.end());
}

bool requireArity(const std::vector<std::string> &args, std::size_t count) {
    return args.size() == count;
}
