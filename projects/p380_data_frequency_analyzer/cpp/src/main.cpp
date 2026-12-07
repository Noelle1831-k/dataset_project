#include "app.hpp"

static void err(const char *code) {
    std::cout << "ERR " << code << std::endl;
}

static void cmdNew(App &app, const std::vector<std::string> &args) {
    if (args.size() != 2) {
        err("SYNTAX");
        return;
    }
    long long cap = 0;
    if (!validName(args[0]) || !parseCap(args[1], cap)) {
        err("ARG");
        return;
    }
    doNew(app, args[0], (int)cap);
}

static void cmdAdd(App &app, const std::vector<std::string> &args) {
    if (args.size() != 2) {
        err("SYNTAX");
        return;
    }
    long long value = 0;
    if (!parseValue(args[1], value)) {
        err("ARG");
        return;
    }
    doAdd(app, args[0], value);
}

static void cmdDel(App &app, const std::vector<std::string> &args) {
    if (args.size() != 2) {
        err("SYNTAX");
        return;
    }
    long long value = 0;
    if (!parseValue(args[1], value)) {
        err("ARG");
        return;
    }
    doDel(app, args[0], value);
}

static void cmdSet(App &app, const std::vector<std::string> &args) {
    if (args.size() != 3) {
        err("SYNTAX");
        return;
    }
    long long slot = 0;
    long long value = 0;
    if (!parseIntToken(args[1], slot) || !parseValue(args[2], value)) {
        err("ARG");
        return;
    }
    doSet(app, args[0], (int)slot, value);
}

static void cmdFreq(App &app, const std::vector<std::string> &args) {
    if (args.size() != 1 && args.size() != 3) {
        err("SYNTAX");
        return;
    }
    int index = findDs(app, args[0]);
    if (index < 0) {
        err("NOENT");
        return;
    }
    bool hasRange = args.size() == 3;
    long long low = 0;
    long long high = 0;
    if (hasRange) {
        if (!parseIntToken(args[1], low) || !parseIntToken(args[2], high)) {
            err("ARG");
            return;
        }
        if (low > high) {
            err("RANGE");
            return;
        }
    }
    std::vector<FreqRow> table;
    long long matched = 0;
    freqTable(app.sets[index], hasRange, low, hasRange, high, table, matched);
    std::cout << "FREQ " << args[0] << " " << table.size() << " " << matched << std::endl;
    for (int i = 0; i < (int)table.size(); i += 1) {
        std::cout << "v " << table[i].value << " c " << table[i].count << std::endl;
    }
}

static void cmdTop(App &app, const std::vector<std::string> &args) {
    if (args.size() != 2) {
        err("SYNTAX");
        return;
    }
    long long count = 0;
    if (!parsePositive(args[1], count)) {
        err("ARG");
        return;
    }
    int index = findDs(app, args[0]);
    if (index < 0) {
        err("NOENT");
        return;
    }
    printTop(app.sets[index], args[0], (int)count);
}

static void cmdStats(App &app, const std::vector<std::string> &args) {
    if (args.size() != 1) {
        err("SYNTAX");
        return;
    }
    int index = findDs(app, args[0]);
    if (index < 0) {
        err("NOENT");
        return;
    }
    if (app.sets[index].values.size() == 0) {
        err("EMPTY");
        return;
    }
    printStats(app.sets[index], args[0]);
}

static void cmdUndo(App &app, const std::vector<std::string> &args) {
    if (args.size() > 1) {
        err("SYNTAX");
        return;
    }
    long long count = 1;
    if (args.size() == 1 && !parsePositive(args[0], count)) {
        err("ARG");
        return;
    }
    int applied = undoMany(app, (int)count);
    if (applied < 0) {
        err("UNDO");
        return;
    }
    std::cout << "OK UNDO " << applied << " " << app.hist.size() << std::endl;
}

static bool runLine(App &app, const std::string &line) {
    std::vector<std::string> tokens;
    splitWs(line, tokens);
    if (tokens.size() == 0) {
        return true;
    }
    std::vector<std::string> args;
    for (size_t i = 1; i < tokens.size(); i += 1) {
        args.push_back(tokens[i]);
    }
    const std::string &cmd = tokens[0];
    if (cmd == "QUIT") {
        if (args.size() != 0) {
            err("SYNTAX");
            return true;
        }
        return false;
    }
    if (cmd == "NEW") {
        cmdNew(app, args);
    } else if (cmd == "ADD") {
        cmdAdd(app, args);
    } else if (cmd == "DEL") {
        cmdDel(app, args);
    } else if (cmd == "SET") {
        cmdSet(app, args);
    } else if (cmd == "FREQ") {
        cmdFreq(app, args);
    } else if (cmd == "TOP") {
        cmdTop(app, args);
    } else if (cmd == "STATS") {
        cmdStats(app, args);
    } else if (cmd == "UNDO") {
        cmdUndo(app, args);
    } else {
        err("CMD");
    }
    return true;
}

int main() {
    App app;
    std::string line;
    while (std::getline(std::cin, line)) {
        if (!runLine(app, line)) {
            break;
        }
    }
    return 0;
}
