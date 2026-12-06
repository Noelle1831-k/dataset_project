#include "app.hpp"

#include <cctype>
#include <iostream>

std::vector<std::string> split_tokens(const std::string &line) {
    std::vector<std::string> tokens;
    std::size_t index = 0;
    while (index < line.size()) {
        while (index < line.size() && std::isspace(static_cast<unsigned char>(line[index]))) {
            index += 1;
        }
        std::size_t start = index;
        while (index < line.size() && !std::isspace(static_cast<unsigned char>(line[index]))) {
            index += 1;
        }
        if (start < index) {
            tokens.push_back(line.substr(start, index - start));
        }
    }
    return tokens;
}

std::string trim_line(const std::string &line) {
    std::size_t start = 0;
    std::size_t finish = line.size();
    while (start < finish && std::isspace(static_cast<unsigned char>(line[start]))) {
        start += 1;
    }
    while (finish > start && std::isspace(static_cast<unsigned char>(line[finish - 1]))) {
        finish -= 1;
    }
    return line.substr(start, finish - start);
}

std::vector<std::string> list_block(const Store &store, const std::vector<std::string> &args) {
    ListParse parsed = parse_list(args);
    if (!parsed.ok) {
        return {"ERR " + parsed.error};
    }
    std::vector<Record> records = store.all();
    std::map<std::string, int> occurrences = source_occurrences(records);
    std::vector<Record> selected = filter_records(store, parsed.category, parsed.low, parsed.high);
    std::vector<std::string> lines = {"COUNT " + std::to_string(selected.size())};
    for (const Record &record : selected) {
        int score = risk_score(record, occurrences);
        lines.push_back(std::to_string(record.id) + " " + std::to_string(record.severity) +
                        " " + record.category + " " + record.source + " " + std::to_string(score));
    }
    return lines;
}

std::vector<std::string> top_block(const Store &store, const std::vector<std::string> &args) {
    NumberParse parsed = parse_limit(args, 1000);
    if (!parsed.ok) {
        return {"ERR " + parsed.error};
    }
    std::vector<Record> records = store.all();
    std::map<std::string, int> occurrences = source_occurrences(records);
    std::vector<Ranked> ranked = ranked_records(records, occurrences, parsed.value);
    std::vector<std::string> lines = {"COUNT " + std::to_string(ranked.size())};
    for (const Ranked &entry : ranked) {
        lines.push_back(std::to_string(entry.record.id) + " " + std::to_string(entry.score) +
                        " " + std::to_string(entry.record.severity));
    }
    return lines;
}

std::vector<std::string> plan_block(const Store &store, const std::vector<std::string> &args) {
    NumberParse parsed = parse_capacity(args);
    if (!parsed.ok) {
        return {"ERR " + parsed.error};
    }
    std::vector<Record> records = store.all();
    std::map<std::string, int> occurrences = source_occurrences(records);
    Plan plan = plan_response(records, occurrences, parsed.value);
    std::vector<std::string> lines = {"VALUE " + std::to_string(plan.value),
                                      "COST " + std::to_string(plan.cost),
                                      "COUNT " + std::to_string(plan.chosen.size())};
    std::string ids = "IDS";
    for (int record_id : plan.chosen) {
        ids += " " + std::to_string(record_id);
    }
    lines.push_back(ids);
    return lines;
}

std::vector<std::string> stats_block(const Store &store, const History &history) {
    Stats stats = build_stats(store.all(), history.depth());
    std::vector<std::string> lines = {
        "COUNT " + std::to_string(stats.count),
        "TOTAL " + std::to_string(stats.total),
        "MEAN " + std::to_string(stats.mean),
        "MEDIAN " + std::to_string(stats.median),
        "MAX " + std::to_string(stats.maximum),
        "MIN " + std::to_string(stats.minimum),
        "UNDO " + std::to_string(stats.undo),
    };
    std::vector<std::string> report = category_report(stats);
    lines.insert(lines.end(), report.begin(), report.end());
    return lines;
}

bool execute_line(const std::string &line, Store &store, History &history,
                  std::vector<std::string> &output) {
    std::vector<std::string> tokens = split_tokens(line);
    if (tokens.empty()) {
        return true;
    }
    std::string command = uppercase(tokens[0]);
    std::vector<std::string> args(tokens.begin() + 1, tokens.end());
    if (command == "QUIT") {
        return false;
    }
    if (command == "ADD" || command == "UPDATE") {
        RecordParse parsed = parse_record(args);
        if (!parsed.ok) {
            output.push_back("ERR " + parsed.error);
            return true;
        }
        std::string code = command == "ADD"
            ? add_record(store, history, parsed.record)
            : update_record(store, history, parsed.record);
        if (!code.empty()) {
            output.push_back("ERR " + code);
            return true;
        }
        output.push_back("OK " + command + " " + std::to_string(parsed.record.id));
        return true;
    }
    if (command == "DELETE") {
        IdParse parsed = parse_id(args);
        if (!parsed.ok) {
            output.push_back("ERR " + parsed.error);
            return true;
        }
        std::string code = delete_record(store, history, parsed.value);
        if (!code.empty()) {
            output.push_back("ERR " + code);
            return true;
        }
        output.push_back("OK DELETE " + std::to_string(parsed.value));
        return true;
    }
    if (command == "UNDO") {
        if (!args.empty()) {
            output.push_back("ERR ARGS");
            return true;
        }
        std::string kind = undo_last(store, history);
        if (kind == "EMPTY") {
            output.push_back("ERR EMPTY");
            return true;
        }
        output.push_back("OK UNDO " + kind);
        return true;
    }
    if (command == "LIST") {
        output = list_block(store, args);
        return true;
    }
    if (command == "TOP") {
        output = top_block(store, args);
        return true;
    }
    if (command == "PLAN") {
        output = plan_block(store, args);
        return true;
    }
    if (command == "STATS") {
        if (!args.empty()) {
            output.push_back("ERR ARGS");
            return true;
        }
        output = stats_block(store, history);
        return true;
    }
    output.push_back("ERR CMD");
    return true;
}

int main() {
    Store store;
    History history;
    std::string line;
    while (std::getline(std::cin, line)) {
        std::string trimmed = trim_line(line);
        if (trimmed.empty()) {
            continue;
        }
        std::vector<std::string> output;
        bool keep_going = true;
        try {
            keep_going = execute_line(trimmed, store, history, output);
        } catch (...) {
            output = {"ERR INTERNAL"};
        }
        if (!keep_going) {
            break;
        }
        for (const std::string &item : output) {
            std::cout << item << "\n";
        }
    }
    return 0;
}
