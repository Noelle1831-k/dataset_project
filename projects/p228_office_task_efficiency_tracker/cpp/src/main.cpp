#include "app.hpp"

#include <iostream>

static std::string trimLine(const std::string &line)
{
    std::size_t start = 0;
    std::size_t end = line.size();
    while (start < end) {
        char ch = line[start];
        if (ch != ' ' && ch != '\t' && ch != '\r' && ch != '\n') {
            break;
        }
        start += 1;
    }
    while (end > start) {
        char ch = line[end - 1];
        if (ch != ' ' && ch != '\t' && ch != '\r' && ch != '\n') {
            break;
        }
        end -= 1;
    }
    return line.substr(start, end - start);
}

static std::string upperVerb(const std::string &token)
{
    std::string out = token;
    for (std::size_t i = 0; i < out.size(); i += 1) {
        if (out[i] >= 'a' && out[i] <= 'z') {
            out[i] = static_cast<char>(out[i] - 32);
        }
    }
    return out;
}

std::vector<std::string> dispatch(Store &storeObj, History &hist,
                                  const std::string &verb,
                                  const std::vector<std::string> &args)
{
    std::vector<std::string> lines;
    if (verb == "ADD" || verb == "LOG" || verb == "DONE" || verb == "DEL") {
        hist.record(storeObj);
        Outcome result = applyMutation(storeObj, verb, args);
        if (!result.ok) {
            hist.discard();
            lines.push_back("ERR " + result.code);
            return lines;
        }
        return result.lines;
    }
    if (verb == "UNDO") {
        if (!args.empty()) {
            lines.push_back("ERR ARG");
            return lines;
        }
        int remaining = hist.undo(storeObj);
        if (remaining < 0) {
            lines.push_back("ERR EMPTY");
            return lines;
        }
        lines.push_back("OK UNDO " + std::to_string(remaining));
        return lines;
    }
    Outcome result;
    result.ok = false;
    result.code = "CMD";
    if (verb == "LIST") {
        result = runList(storeObj, args);
    } else if (verb == "RANK") {
        result = runRank(storeObj, args);
    } else if (verb == "STATS") {
        result = runStats(storeObj, args);
    } else if (verb == "PLAN") {
        result = runPlan(storeObj, args);
    }
    if (!result.ok) {
        lines.push_back("ERR " + result.code);
        return lines;
    }
    return result.lines;
}

std::vector<std::string> execute(Store &storeObj, History &hist,
                                 const std::string &line)
{
    std::vector<std::string> tokens = tokenize(line);
    if (tokens.empty()) {
        return std::vector<std::string>();
    }
    std::vector<std::string> args;
    for (std::size_t i = 1; i < tokens.size(); i += 1) {
        args.push_back(tokens[i]);
    }
    return dispatch(storeObj, hist, upperVerb(tokens[0]), args);
}

int main(void)
{
    Store storeObj;
    History hist;
    std::string raw;
    while (std::getline(std::cin, raw)) {
        std::string line = trimLine(raw);
        if (line.empty()) {
            continue;
        }
        std::vector<std::string> tokens = tokenize(line);
        if (!tokens.empty() && upperVerb(tokens[0]) == "QUIT") {
            break;
        }
        std::vector<std::string> lines;
        try {
            lines = execute(storeObj, hist, line);
        } catch (...) {
            lines.push_back("ERR CMD");
        }
        for (std::size_t i = 0; i < lines.size(); i += 1) {
            std::cout << lines[i] << "\n";
        }
    }
    return 0;
}
