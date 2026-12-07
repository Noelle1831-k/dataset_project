#include "app.hpp"

#include <iostream>
#include <sstream>

static bool is_blank_char(char ch) {
    return ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n';
}

static std::string trim_line(const std::string &text) {
    std::size_t begin = 0;
    while (begin < text.size() && is_blank_char(text[begin])) {
        ++begin;
    }
    std::size_t end = text.size();
    while (end > begin && is_blank_char(text[end - 1])) {
        --end;
    }
    return text.substr(begin, end - begin);
}

static std::string upper_word(const std::string &text) {
    std::string result = text;
    for (std::size_t index = 0; index < result.size(); ++index) {
        if (result[index] >= 'a' && result[index] <= 'z') {
            result[index] = static_cast<char>(result[index] - 'a' + 'A');
        }
    }
    return result;
}

static std::string format_record(const Match &record) {
    return "MATCH " + record.id + " " + record.sport + " " + record.player +
           " " + std::to_string(record.goals) + " " +
           std::to_string(record.assists) + " " +
           std::to_string(record.minutes) + " " +
           std::to_string(record.rating) + " " +
           std::to_string(performance_score(record));
}

static std::vector<std::string> dispatch(const std::vector<std::string> &tokens,
                                         Store &store, History &history) {
    std::string command = upper_word(tokens[0]);
    std::vector<std::string> args(tokens.begin() + 1, tokens.end());
    std::vector<std::string> output;
    if (command == "ADD") {
        AddFields fields = parse_add(args);
        MutationResult result = apply_add(store, history, fields);
        output.push_back("OK " + result.action + " " + result.id);
        return output;
    }
    if (command == "UPDATE") {
        UpdateFields fields = parse_update(args);
        MutationResult result = apply_update(store, history, fields);
        output.push_back("OK " + result.action + " " + result.id);
        return output;
    }
    if (command == "DELETE") {
        std::string id = parse_id(args);
        MutationResult result = apply_delete(store, history, id);
        output.push_back("OK " + result.action + " " + result.id);
        return output;
    }
    if (command == "UNDO") {
        if (!args.empty()) {
            throw AppError("SYNTAX");
        }
        MutationResult result = apply_undo(store, history);
        output.push_back("OK UNDO " + result.action + " " + result.id);
        return output;
    }
    if (command == "LIST") {
        ListOptions options = parse_list(args);
        std::vector<Match> matches = list_matches(store, options.has_sport,
                                                  options.sport, options.has_minimum,
                                                  options.minimum);
        output.push_back("LIST " + std::to_string(matches.size()));
        for (std::size_t index = 0; index < matches.size(); ++index) {
            output.push_back(format_record(matches[index]));
        }
        return output;
    }
    if (command == "TOP") {
        TopOptions options = parse_top(args);
        std::vector<Match> matches = filter_matches(store, options.has_sport,
                                                    options.sport, false, 0);
        std::vector<RankedMatch> ranked = rank_matches(matches, options.limit);
        output.push_back("TOP " + std::to_string(ranked.size()));
        for (std::size_t index = 0; index < ranked.size(); ++index) {
            output.push_back("RANK " + std::to_string(index + 1) + " " +
                             ranked[index].record.id + " " +
                             std::to_string(ranked[index].score));
        }
        return output;
    }
    if (command == "STATS") {
        StatsOptions options = parse_stats(args);
        std::vector<Match> matches = filter_matches(store, options.has_sport,
                                                    options.sport, false, 0);
        StatsSummary summary = summarize(matches);
        output.push_back(format_stats(summary));
        return output;
    }
    throw AppError("UNKNOWN");
}

int main() {
    Store store;
    History history;
    std::string raw;
    while (std::getline(std::cin, raw)) {
        std::string line = trim_line(raw);
        if (line.empty()) {
            continue;
        }
        std::istringstream stream(line);
        std::vector<std::string> tokens;
        std::string token;
        while (stream >> token) {
            tokens.push_back(token);
        }
        if (upper_word(tokens[0]) == "QUIT") {
            break;
        }
        try {
            std::vector<std::string> output = dispatch(tokens, store, history);
            for (std::size_t index = 0; index < output.size(); ++index) {
                std::cout << output[index] << '\n';
            }
        } catch (const AppError &error) {
            std::cout << "ERR " << error.code << '\n';
        }
    }
    return 0;
}
