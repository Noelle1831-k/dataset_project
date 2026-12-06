#include "app.hpp"

namespace ep {

bool parseSignedInt(const std::string &token, long long &value) {
    if (token.empty()) {
        return false;
    }
    char *end = nullptr;
    errno = 0;
    long long parsed = std::strtoll(token.c_str(), &end, 10);
    if (end == token.c_str() || *end != '\0' || errno == ERANGE) {
        return false;
    }
    value = parsed;
    return true;
}

std::string normalizeCategory(const std::string &token, bool allowAll) {
    if (token.empty()) {
        return "";
    }
    std::string lowered = token;
    for (char &character : lowered) {
        if (character >= 'A' && character <= 'Z') {
            character = static_cast<char>(character + 32);
        }
    }
    if (lowered == "all") {
        return allowAll ? "ALL" : "";
    }
    if (static_cast<int>(lowered.size()) > MAX_CATEGORY_LENGTH) {
        return "";
    }
    char first = lowered[0];
    if (!((first >= 'a' && first <= 'z') || (first >= '0' && first <= '9'))) {
        return "";
    }
    for (char character : lowered) {
        if ((character >= 'a' && character <= 'z') ||
            (character >= '0' && character <= '9')) {
            continue;
        }
        if (character != '_' && character != '-') {
            return "";
        }
    }
    return lowered;
}

static Command makeError(const std::string &code) {
    Command command;
    command.op = "ERROR";
    command.error = code;
    return command;
}

static Command makeOperation(const std::string &word) {
    Command command;
    command.op = word;
    return command;
}

static bool isKnownOperation(const std::string &word) {
    return word == "ADD" || word == "UPDATE" || word == "DELETE" ||
           word == "BUDGET" || word == "QUERY" || word == "TOP" ||
           word == "REPORT" || word == "UNDO" || word == "QUIT";
}

Command parseLine(const std::string &line) {
    std::istringstream stream(line);
    std::vector<std::string> parts;
    std::string token;
    while (stream >> token) {
        parts.push_back(token);
    }
    if (parts.empty()) {
        return makeOperation("EMPTY");
    }
    std::string word = parts[0];
    for (char &character : word) {
        if (character >= 'a' && character <= 'z') {
            character = static_cast<char>(character - 32);
        }
    }
    if (!isKnownOperation(word)) {
        return makeError("ERR CMD");
    }
    if (word == "QUIT" || word == "UNDO") {
        if (parts.size() != 1) {
            return makeError("ERR ARG");
        }
        return makeOperation(word);
    }
    if (word == "ADD" || word == "UPDATE") {
        if (parts.size() != 5) {
            return makeError("ERR ARG");
        }
        long long id = 0;
        long long amount = 0;
        long long day = 0;
        Command command = makeOperation(word);
        command.category = normalizeCategory(parts[2], false);
        if (!parseSignedInt(parts[1], id) || command.category.empty() ||
            !parseSignedInt(parts[3], amount) || !parseSignedInt(parts[4], day)) {
            return makeError("ERR ARG");
        }
        if (id < 1 || id > MAX_ID || amount < 0 || amount > MAX_AMOUNT) {
            return makeError("ERR RANGE");
        }
        if (day < 0 || day > MAX_DAY) {
            return makeError("ERR RANGE");
        }
        command.id = static_cast<int>(id);
        command.amount = amount;
        command.day = static_cast<int>(day);
        return command;
    }
    if (word == "DELETE") {
        if (parts.size() != 2) {
            return makeError("ERR ARG");
        }
        long long id = 0;
        if (!parseSignedInt(parts[1], id)) {
            return makeError("ERR ARG");
        }
        if (id < 1 || id > MAX_ID) {
            return makeError("ERR RANGE");
        }
        Command command = makeOperation("DELETE");
        command.id = static_cast<int>(id);
        return command;
    }
    if (word == "BUDGET") {
        if (parts.size() != 3) {
            return makeError("ERR ARG");
        }
        std::string category = normalizeCategory(parts[1], false);
        long long limit = 0;
        if (category.empty() || !parseSignedInt(parts[2], limit)) {
            return makeError("ERR ARG");
        }
        if (limit < 0 || limit > MAX_LIMIT) {
            return makeError("ERR RANGE");
        }
        Command command = makeOperation("BUDGET");
        command.category = category;
        command.limit = limit;
        return command;
    }
    if (word == "QUERY" || word == "TOP") {
        if (parts.size() != 4) {
            return makeError("ERR ARG");
        }
        long long count = 0;
        long long start = 0;
        long long end = 0;
        std::string category = "ALL";
        if (word == "QUERY") {
            category = normalizeCategory(parts[1], true);
        } else if (!parseSignedInt(parts[1], count)) {
            return makeError("ERR ARG");
        }
        if ((word == "QUERY" && category.empty()) ||
            !parseSignedInt(parts[2], start) || !parseSignedInt(parts[3], end)) {
            return makeError("ERR ARG");
        }
        if (word == "TOP" && (count < 1 || count > MAX_K)) {
            return makeError("ERR RANGE");
        }
        if (start < 0 || start > MAX_DAY || end < 0 || end > MAX_DAY) {
            return makeError("ERR RANGE");
        }
        if (start > end) {
            return makeError("ERR RANGE");
        }
        Command command = makeOperation(word);
        command.category = category;
        command.start = static_cast<int>(start);
        command.end = static_cast<int>(end);
        command.k = static_cast<int>(count);
        return command;
    }
    if (word == "REPORT") {
        if (parts.size() != 3) {
            return makeError("ERR ARG");
        }
        long long start = 0;
        long long end = 0;
        if (!parseSignedInt(parts[1], start) || !parseSignedInt(parts[2], end)) {
            return makeError("ERR ARG");
        }
        if (start < 0 || start > MAX_DAY || end < 0 || end > MAX_DAY) {
            return makeError("ERR RANGE");
        }
        if (start > end) {
            return makeError("ERR RANGE");
        }
        Command command = makeOperation("REPORT");
        command.start = static_cast<int>(start);
        command.end = static_cast<int>(end);
        return command;
    }
    return makeError("ERR CMD");
}

}  // namespace ep
