#include <iostream>
#include "app.hpp"

std::vector<std::string> render_stat(State &state, const std::vector<std::string> &args) {
    if (args.size() != 1) {
        return std::vector<std::string>{"ERR SYNTAX"};
    }
    int fid = 0;
    if (!parse_id(args[0], fid)) {
        return std::vector<std::string>{"ERR ARG"};
    }
    StatReport report;
    if (!stat_report(state, fid, report)) {
        return std::vector<std::string>{"ERR NOT_FOUND"};
    }
    std::string line = "OK " + std::to_string(report.id) + " " + report.path;
    line += " " + std::to_string(report.own);
    line += " " + std::to_string(report.files);
    line += " " + std::to_string(report.total);
    line += " " + std::to_string(report.total_files);
    line += " " + std::to_string(report.depth);
    line += " " + std::to_string(report.children);
    line += " " + std::to_string(report.descendants);
    return std::vector<std::string>{line};
}

std::vector<std::string> render_top(State &state, const std::vector<std::string> &args) {
    if (args.size() != 1) {
        return std::vector<std::string>{"ERR SYNTAX"};
    }
    long long count = 0;
    if (!parse_int(args[0], count) || count <= 0) {
        return std::vector<std::string>{"ERR ARG"};
    }
    std::vector<RankRow> rows = top_k(state, count);
    std::vector<std::string> lines;
    lines.push_back("OK " + std::to_string(rows.size()));
    for (std::size_t i = 0; i < rows.size(); i += 1) {
        std::string row = std::to_string(rows[i].id) + " " + rows[i].path;
        row += " " + std::to_string(rows[i].total);
        row += " " + std::to_string(rows[i].files);
        lines.push_back(row);
    }
    return lines;
}

std::vector<std::string> render_range(State &state, const std::vector<std::string> &args) {
    if (args.size() != 2) {
        return std::vector<std::string>{"ERR SYNTAX"};
    }
    long long low = 0;
    long long high = 0;
    if (!parse_nonneg(args[0], low) || !parse_nonneg(args[1], high)) {
        return std::vector<std::string>{"ERR ARG"};
    }
    if (low > high) {
        return std::vector<std::string>{"ERR RANGE"};
    }
    std::vector<RangeRow> rows = range_scan(state, low, high);
    std::vector<std::string> lines;
    lines.push_back("OK " + std::to_string(rows.size()));
    for (std::size_t i = 0; i < rows.size(); i += 1) {
        std::string row = std::to_string(rows[i].folder.id) + " " + rows[i].path;
        row += " " + std::to_string(rows[i].folder.size);
        row += " " + std::to_string(rows[i].folder.files);
        lines.push_back(row);
    }
    return lines;
}

std::vector<std::string> dispatch(State &state, const std::vector<std::string> &tokens) {
    std::string command = command_of(tokens);
    std::vector<std::string> args(tokens.begin() + (tokens.empty() ? 0 : 1), tokens.end());
    if (command == "ADD") {
        return do_add(state, args);
    }
    if (command == "UPD") {
        return do_update(state, args);
    }
    if (command == "DEL") {
        return do_delete(state, args);
    }
    if (command == "UNDO") {
        if (!args.empty()) {
            return std::vector<std::string>{"ERR SYNTAX"};
        }
        return undo(state);
    }
    if (command == "STAT") {
        return render_stat(state, args);
    }
    if (command == "TOP") {
        return render_top(state, args);
    }
    if (command == "RANGE") {
        return render_range(state, args);
    }
    if (command == "AGG") {
        if (!args.empty()) {
            return std::vector<std::string>{"ERR SYNTAX"};
        }
        return format_agg(state);
    }
    return std::vector<std::string>{"ERR CMD"};
}

int main(void) {
    State state = new_state();
    std::string line;
    while (std::getline(std::cin, line)) {
        std::vector<std::string> tokens = tokenize(line);
        if (tokens.empty()) {
            continue;
        }
        if (command_of(tokens) == "QUIT") {
            break;
        }
        std::vector<std::string> out = dispatch(state, tokens);
        for (std::size_t i = 0; i < out.size(); i += 1) {
            std::printf("%s\n", out[i].c_str());
        }
    }
    return 0;
}
