#include "app.hpp"

#include <iostream>

static std::vector<std::string> handleAdd(Dataset &dataset, History &history, const std::vector<std::string> &tokens) {
    std::vector<std::string> out;
    if (tokens.size() != 3) {
        out.push_back("ERR SYNTAX");
        return out;
    }
    std::string ident;
    if (!parseId(tokens[1], ident)) {
        out.push_back("ERR SYNTAX");
        return out;
    }
    Parse value = parseValue(tokens[2]);
    if (!value.ok) {
        Parse raw = parseInteger(tokens[2]);
        out.push_back(raw.ok ? "ERR RANGE" : "ERR TYPE");
        return out;
    }
    std::string code = addRecord(dataset, history, ident, value.value);
    out.push_back(code.empty() ? "OK " + std::to_string(dsCount(dataset)) : "ERR " + code);
    return out;
}

static std::vector<std::string> handleSet(Dataset &dataset, History &history, const std::vector<std::string> &tokens) {
    std::vector<std::string> out;
    if (tokens.size() != 3) {
        out.push_back("ERR SYNTAX");
        return out;
    }
    std::string ident;
    if (!parseId(tokens[1], ident)) {
        out.push_back("ERR SYNTAX");
        return out;
    }
    Parse value = parseValue(tokens[2]);
    if (!value.ok) {
        Parse raw = parseInteger(tokens[2]);
        out.push_back(raw.ok ? "ERR RANGE" : "ERR TYPE");
        return out;
    }
    std::string code = setRecord(dataset, history, ident, value.value);
    out.push_back(code.empty() ? "OK " + std::to_string(dsCount(dataset)) : "ERR " + code);
    return out;
}

static std::vector<std::string> handleDel(Dataset &dataset, History &history, const std::vector<std::string> &tokens) {
    std::vector<std::string> out;
    if (tokens.size() != 2) {
        out.push_back("ERR SYNTAX");
        return out;
    }
    std::string ident;
    if (!parseId(tokens[1], ident)) {
        out.push_back("ERR SYNTAX");
        return out;
    }
    std::string code = delRecord(dataset, history, ident);
    out.push_back(code.empty() ? "OK " + std::to_string(dsCount(dataset)) : "ERR " + code);
    return out;
}

static std::vector<std::string> handleBatch(Dataset &dataset, History &history, const std::vector<std::string> &tokens) {
    std::vector<std::string> out;
    Parse size = parseInteger(tokens.size() >= 2 ? tokens[1] : std::string());
    if (!size.ok) {
        out.push_back("ERR TYPE");
        return out;
    }
    if (!batchLimitOk(size.value)) {
        out.push_back("ERR RANGE");
        return out;
    }
    std::size_t expect = 2 + static_cast<std::size_t>(size.value) * 2;
    if (tokens.size() != expect) {
        out.push_back("ERR SYNTAX");
        return out;
    }
    std::vector<Record> entries;
    int index = 0;
    while (index < size.value) {
        std::string ident;
        if (!parseId(tokens[2 + static_cast<std::size_t>(index) * 2], ident)) {
            out.push_back("ERR SYNTAX");
            return out;
        }
        const std::string &rawToken = tokens[3 + static_cast<std::size_t>(index) * 2];
        Parse value = parseValue(rawToken);
        if (!value.ok) {
            Parse raw = parseInteger(rawToken);
            out.push_back(raw.ok ? "ERR RANGE" : "ERR TYPE");
            return out;
        }
        Record entry;
        entry.id = ident;
        entry.value = value.value;
        entries.push_back(entry);
        index += 1;
    }
    std::string code = batchApply(dataset, history, entries);
    out.push_back(code.empty() ? "OK " + std::to_string(dsCount(dataset)) : "ERR " + code);
    return out;
}

static std::vector<std::string> handleUndo(Dataset &dataset, History &history, const std::vector<std::string> &tokens) {
    std::vector<std::string> out;
    if (tokens.size() != 1) {
        out.push_back("ERR SYNTAX");
        return out;
    }
    int restored = histUndo(dataset, history);
    if (restored < 0) {
        out.push_back("ERR EMPTY");
        return out;
    }
    out.push_back("OK " + std::to_string(dsCount(dataset)));
    return out;
}

static std::vector<std::string> handleList(Dataset &dataset, History &history, const std::vector<std::string> &tokens) {
    std::vector<std::string> out;
    (void)history;
    if (tokens.size() != 1 && tokens.size() != 3) {
        out.push_back("ERR SYNTAX");
        return out;
    }
    int low = kValueMin;
    int high = kValueMax;
    if (tokens.size() == 3) {
        Parse lowToken = parseInteger(tokens[1]);
        Parse highToken = parseInteger(tokens[2]);
        if (!lowToken.ok || !highToken.ok) {
            out.push_back("ERR TYPE");
            return out;
        }
        low = lowToken.value;
        high = highToken.value;
        if (!boundsValid(low, high)) {
            out.push_back("ERR RANGE");
            return out;
        }
    }
    return formatListing(scan(dataset, low, high));
}

static std::vector<std::string> handleStats(Dataset &dataset, History &history, const std::vector<std::string> &tokens) {
    std::vector<std::string> out;
    (void)history;
    if (tokens.size() != 1) {
        out.push_back("ERR SYNTAX");
        return out;
    }
    out.push_back(formatStats(computeStats(dataset)));
    return out;
}

static std::vector<std::string> handleAnom(Dataset &dataset, History &history, const std::vector<std::string> &tokens) {
    std::vector<std::string> out;
    (void)history;
    if (tokens.size() != 3) {
        out.push_back("ERR SYNTAX");
        return out;
    }
    Parse alpha = parseBounded(tokens[1], 1, 10000);
    if (!alpha.ok) {
        out.push_back(parseInteger(tokens[1]).ok ? "ERR RANGE" : "ERR TYPE");
        return out;
    }
    Parse limit = parseBounded(tokens[2], 1, 100);
    if (!limit.ok) {
        out.push_back(parseInteger(tokens[2]).ok ? "ERR RANGE" : "ERR TYPE");
        return out;
    }
    std::pair<std::size_t, std::vector<Anomaly> > result = detect(dataset, alpha.value, static_cast<std::size_t>(limit.value));
    return formatAnomaly(result.first, result.second);
}

std::vector<std::string> dispatch(Dataset &dataset, History &history, const std::string &line) {
    std::vector<std::string> tokens = tokenize(line);
    std::vector<std::string> out;
    if (tokens.empty()) {
        return out;
    }
    std::string command = tokens[0];
    for (std::size_t index = 0; index < command.size(); index += 1) {
        command[index] = static_cast<char>(std::toupper(static_cast<unsigned char>(command[index])));
    }
    if (command == "ADD") {
        return handleAdd(dataset, history, tokens);
    }
    if (command == "SET") {
        return handleSet(dataset, history, tokens);
    }
    if (command == "DEL") {
        return handleDel(dataset, history, tokens);
    }
    if (command == "BATCH") {
        return handleBatch(dataset, history, tokens);
    }
    if (command == "UNDO") {
        return handleUndo(dataset, history, tokens);
    }
    if (command == "LIST") {
        return handleList(dataset, history, tokens);
    }
    if (command == "STATS") {
        return handleStats(dataset, history, tokens);
    }
    if (command == "ANOM") {
        return handleAnom(dataset, history, tokens);
    }
    out.push_back("ERR CMD");
    return out;
}

std::vector<std::string> runLines(const std::vector<std::string> &lines) {
    Dataset dataset;
    History history;
    datasetInit(dataset);
    historyInit(history);
    std::vector<std::string> output;
    for (std::size_t index = 0; index < lines.size(); index += 1) {
        std::vector<std::string> tokens = tokenize(lines[index]);
        if (tokens.empty()) {
            continue;
        }
        std::string command = tokens[0];
        for (std::size_t probe = 0; probe < command.size(); probe += 1) {
            command[probe] = static_cast<char>(std::toupper(static_cast<unsigned char>(command[probe])));
        }
        if (command == "QUIT" || command == "EOF") {
            break;
        }
        std::vector<std::string> produced = dispatch(dataset, history, lines[index]);
        for (std::size_t probe = 0; probe < produced.size(); probe += 1) {
            output.push_back(produced[probe]);
        }
    }
    return output;
}

int main(void) {
    std::vector<std::string> lines;
    std::string line;
    while (std::getline(std::cin, line)) {
        lines.push_back(line);
    }
    std::vector<std::string> output = runLines(lines);
    for (std::size_t index = 0; index < output.size(); index += 1) {
        std::cout << output[index] << "\n";
    }
    return 0;
}
