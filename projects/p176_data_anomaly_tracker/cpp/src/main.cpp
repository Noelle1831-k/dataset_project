#include "app.hpp"
#include <algorithm>
#include <iostream>

std::string route_query(State &state, const std::vector<std::string> &parts) {
    if (parts.size() != 4) {
        return "ERR SYNTAX";
    }
    if (!valid_id(parts[1])) {
        return "ERR ARG";
    }
    long long low = 0;
    long long high = 0;
    if (!parse_bounds(parts, 2, &low, &high)) {
        return "ERR ARG";
    }
    auto found = state.series.find(parts[1]);
    if (found == state.series.end()) {
        return "ERR NOT_FOUND";
    }
    return query_range(state, found->second, low, high);
}

std::string execute(State &state, const std::string &line) {
    std::vector<std::string> parts = tokenize(line);
    if (parts.empty()) {
        return "";
    }
    std::string command = parts[0];
    std::transform(command.begin(), command.end(), command.begin(), ::toupper);
    if (command == "QUIT") {
        return "";
    }
    if (command == "SERIES") {
        return create_series(state, parts);
    }
    if (command == "DELETE") {
        return delete_series(state, parts);
    }
    if (command == "OBSERVE") {
        return observe(state, parts);
    }
    if (command == "ANALYZE") {
        return analyze(state, parts);
    }
    if (command == "ACK") {
        return acknowledge(state, parts);
    }
    if (command == "QUERY") {
        return route_query(state, parts);
    }
    if (command == "RANK") {
        return rank_series(state, parts);
    }
    if (command == "STATS") {
        return parts.size() == 1 ? global_stats(state) : "ERR SYNTAX";
    }
    if (command == "UNDO") {
        return parts.size() == 1 ? undo(state) : "ERR SYNTAX";
    }
    return "ERR UNKNOWN";
}

int main(void) {
    State state;
    std::string line;
    while (std::getline(std::cin, line)) {
        if (line.find_first_not_of(" \t\r") == std::string::npos) {
            continue;
        }
        std::string result = execute(state, line);
        if (!result.empty()) {
            std::cout << result << "\n";
        }
        std::string marker = line;
        while (!marker.empty() && (marker.back() == ' ' || marker.back() == '\t' ||
               marker.back() == '\r')) {
            marker.pop_back();
        }
        if (marker == "QUIT") {
            break;
        }
    }
    return 0;
}
