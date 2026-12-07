#include "app.hpp"
#include <cctype>
#include <iostream>

static std::string upperCase(const std::string &text) {
    std::string result = text;
    for (std::size_t i = 0; i < result.size(); i += 1) {
        result[i] = static_cast<char>(std::toupper(static_cast<unsigned char>(result[i])));
    }
    return result;
}

static std::string lowerCase(const std::string &text) {
    std::string result = text;
    for (std::size_t i = 0; i < result.size(); i += 1) {
        result[i] = static_cast<char>(std::tolower(static_cast<unsigned char>(result[i])));
    }
    return result;
}

static bool dispatch(Store &store, History &history, bool &initialized,
                     const std::string &verb, const std::vector<std::string> &args,
                     std::vector<std::string> &lines, std::string &err, bool &stop) {
    stop = false;
    if (verb == "QUIT") {
        if (!expectArgs(args, 0, err)) {
            return false;
        }
        lines.push_back("BYE");
        stop = true;
        return true;
    }
    if (verb == "INIT") {
        long long cash = 0;
        long long capacity = 0;
        if (!expectArgs(args, 2, err)) {
            return false;
        }
        if (!parseInteger(args[0], 0, MAX_MONEY, "ERR RANGE", cash, err)) {
            return false;
        }
        if (!parseInteger(args[1], 1, MAX_UNITS, "ERR RANGE", capacity, err)) {
            return false;
        }
        store = makeStore(cash, static_cast<int>(capacity));
        clearHistory(history);
        initialized = true;
        char buffer[128];
        std::snprintf(buffer, sizeof(buffer), "OK INIT %lld %d", cash,
                      static_cast<int>(capacity));
        lines.push_back(std::string(buffer));
        return true;
    }
    if (!initialized) {
        err = "ERR NO_INIT";
        return false;
    }
    std::vector<std::string> produced;
    if (verb == "ADD") {
        long long sku = 0;
        long long price = 0;
        long long cost = 0;
        long long stock = 0;
        std::string name;
        std::string category;
        if (!expectArgs(args, 6, err)) {
            return false;
        }
        if (!parseInteger(args[0], 1, MAX_UNITS, "ERR RANGE", sku, err)) {
            return false;
        }
        if (!parseWord(args[1], MAX_NAME, name, err)) {
            return false;
        }
        if (!parseInteger(args[2], 1, MAX_PRICE, "ERR RANGE", price, err)) {
            return false;
        }
        if (!parseInteger(args[3], 1, MAX_PRICE, "ERR RANGE", cost, err)) {
            return false;
        }
        if (!parseInteger(args[4], 0, MAX_UNITS, "ERR RANGE", stock, err)) {
            return false;
        }
        if (!parseWord(args[5], 16, category, err)) {
            return false;
        }
        category = lowerCase(category);
        Store saved = store;
        pushSnapshot(history, saved);
        if (!applyAdd(store, static_cast<int>(sku), name, price, cost,
                      static_cast<int>(stock), category, produced, err)) {
            history.frames.pop_back();
            return false;
        }
    } else if (verb == "PRICE") {
        long long sku = 0;
        long long price = 0;
        if (!expectArgs(args, 2, err)) {
            return false;
        }
        if (!parseInteger(args[0], 1, MAX_UNITS, "ERR RANGE", sku, err)) {
            return false;
        }
        if (!parseInteger(args[1], 1, MAX_PRICE, "ERR RANGE", price, err)) {
            return false;
        }
        Store saved = store;
        pushSnapshot(history, saved);
        if (!applyPrice(store, static_cast<int>(sku), price, produced, err)) {
            history.frames.pop_back();
            return false;
        }
    } else if (verb == "BUY") {
        long long sku = 0;
        long long qty = 0;
        if (!expectArgs(args, 2, err)) {
            return false;
        }
        if (!parseInteger(args[0], 1, MAX_UNITS, "ERR RANGE", sku, err)) {
            return false;
        }
        if (!parseInteger(args[1], 1, MAX_UNITS, "ERR RANGE", qty, err)) {
            return false;
        }
        Store saved = store;
        pushSnapshot(history, saved);
        if (!applyBuy(store, static_cast<int>(sku), static_cast<int>(qty),
                      produced, err)) {
            history.frames.pop_back();
            return false;
        }
    } else if (verb == "MARKET") {
        long long budget = 0;
        if (!expectArgs(args, 1, err)) {
            return false;
        }
        if (!parseInteger(args[0], 1, MAX_MONEY, "ERR RANGE", budget, err)) {
            return false;
        }
        Store saved = store;
        pushSnapshot(history, saved);
        if (!applyMarket(store, budget, produced, err)) {
            history.frames.pop_back();
            return false;
        }
    } else if (verb == "STEP") {
        if (!expectArgs(args, 0, err)) {
            return false;
        }
        Store saved = store;
        pushSnapshot(history, saved);
        if (!applyStep(store, produced, err)) {
            history.frames.pop_back();
            return false;
        }
    } else if (verb == "UNDO") {
        if (!expectArgs(args, 0, err)) {
            return false;
        }
        if (!rollback(history, store)) {
            err = "ERR NO_HISTORY";
            return false;
        }
        char buffer[64];
        std::snprintf(buffer, sizeof(buffer), "OK UNDO %d", store.turn);
        produced.push_back(std::string(buffer));
    } else if (verb == "RANK") {
        long long limit = 0;
        std::vector<const Product *> products;
        if (args.size() != 1 && args.size() != 2) {
            err = "ERR ARGS";
            return false;
        }
        if (!parseInteger(args[0], 0, MAX_UNITS, "ERR RANGE", limit, err)) {
            return false;
        }
        if (args.size() == 2) {
            std::string category;
            if (!parseWord(args[1], 16, category, err)) {
                return false;
            }
            products = listCategory(store, lowerCase(category));
        } else {
            products = listProducts(store);
        }
        produced = rankProducts(products, static_cast<int>(limit));
    } else if (verb == "STATS") {
        if (!expectArgs(args, 0, err)) {
            return false;
        }
        produced = statsLines(store, listProducts(store));
    } else {
        err = "ERR UNKNOWN";
        return false;
    }
    lines = produced;
    return true;
}

int main(void) {
    Store store = makeStore(0, 1);
    History history;
    bool initialized = false;
    std::string line;
    while (std::getline(std::cin, line)) {
        std::vector<std::string> words = tokenizeLine(line);
        if (words.empty()) {
            continue;
        }
        std::string verb = upperCase(words[0]);
        std::vector<std::string> args(words.begin() + 1, words.end());
        if (!isKnownCommand(verb)) {
            std::printf("ERR UNKNOWN\n");
            continue;
        }
        std::vector<std::string> lines;
        std::string err;
        bool stop = false;
        if (!dispatch(store, history, initialized, verb, args, lines, err, stop)) {
            std::printf("%s\n", err.c_str());
            continue;
        }
        for (std::size_t i = 0; i < lines.size(); i += 1) {
            std::printf("%s\n", lines[i].c_str());
        }
        if (stop) {
            break;
        }
    }
    return 0;
}
