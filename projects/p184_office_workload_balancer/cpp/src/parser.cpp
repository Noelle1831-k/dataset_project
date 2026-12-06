#include "app.hpp"

namespace parser {

std::vector<std::string> splitLine(const std::string &line) {
    std::istringstream stream(line);
    std::vector<std::string> tokens;
    std::string token;
    while (stream >> token) {
        tokens.push_back(token);
    }
    return tokens;
}

std::string upperAscii(const std::string &text) {
    std::string result = text;
    for (std::size_t i = 0; i < result.size(); i++) {
        if (result[i] >= 'a' && result[i] <= 'z') {
            result[i] = static_cast<char>(result[i] - 'a' + 'A');
        }
    }
    return result;
}

bool parseInteger(const std::string &token, int low, int high, int &value) {
    if (token.empty()) {
        return false;
    }
    ll number = 0;
    for (std::size_t i = 0; i < token.size(); i++) {
        char ch = token[i];
        if (ch < '0' || ch > '9') {
            return false;
        }
        number = number * 10 + (ch - '0');
        if (number > high) {
            return false;
        }
    }
    if (number < low) {
        return false;
    }
    value = static_cast<int>(number);
    return true;
}

bool validToken(const std::string &token) {
    if (token.empty() || token.size() > 31) {
        return false;
    }
    for (std::size_t i = 0; i < token.size(); i++) {
        unsigned char ch = static_cast<unsigned char>(token[i]);
        if (ch > 127) {
            return false;
        }
    }
    return true;
}

bool validateEmployeeArgs(const std::vector<std::string> &args, Employee &record, std::string &error) {
    if (args.size() != 4) {
        error = "SYNTAX";
        return false;
    }
    int empId = 0;
    int capacity = 0;
    if (!parseInteger(args[0], 1, 1000000, empId) ||
        !parseInteger(args[3], 1, 100000, capacity)) {
        error = "ARG";
        return false;
    }
    if (!validToken(args[1]) || !validToken(args[2])) {
        error = "ARG";
        return false;
    }
    record.id = empId;
    record.name = args[1];
    record.skill = args[2];
    record.capacity = capacity;
    return true;
}

bool validateTaskArgs(const std::vector<std::string> &args, Task &record, std::string &error) {
    if (args.size() != 5) {
        error = "SYNTAX";
        return false;
    }
    int taskId = 0;
    int effort = 0;
    int priority = 0;
    if (!parseInteger(args[0], 1, 1000000, taskId) ||
        !parseInteger(args[3], 1, 100000, effort) ||
        !parseInteger(args[4], 1, 5, priority)) {
        error = "ARG";
        return false;
    }
    if (!validToken(args[1]) || !validToken(args[2])) {
        error = "ARG";
        return false;
    }
    record.id = taskId;
    record.project = args[1];
    record.skill = args[2];
    record.effort = effort;
    record.priority = priority;
    record.status = "pending";
    record.emp = 0;
    return true;
}

bool parseTaskId(const std::vector<std::string> &args, int &taskId, std::string &error) {
    if (args.size() != 1) {
        error = "SYNTAX";
        return false;
    }
    if (!parseInteger(args[0], 1, 1000000, taskId)) {
        error = "ARG";
        return false;
    }
    return true;
}

}
