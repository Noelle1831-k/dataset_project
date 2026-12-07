#include <iostream>

#include "app.hpp"

using namespace std;

static void fail(const string &code) {
    cout << asError(code) << '\n';
}

static void handleInit(const vector<string> &args, Store &state) {
    if (args.size() != 3) {
        fail("ERR_ARG_COUNT");
        return;
    }
    ParseResult cash = parseInteger(args[0], 0, MAX_CASH);
    if (!cash.err.empty()) {
        fail(cash.err);
        return;
    }
    ParseResult capacity = parseInteger(args[1], 1, MAX_PRODUCTS);
    if (!capacity.err.empty()) {
        fail(capacity.err);
        return;
    }
    ParseResult fee = parseInteger(args[2], 0, MAX_PRICE);
    if (!fee.err.empty()) {
        fail(fee.err);
        return;
    }
    state = createStore(cash.value, static_cast<int>(capacity.value), fee.value);
    cout << "OK INIT cash=" << cash.value << " capacity=" << capacity.value
         << " fee=" << fee.value << '\n';
}

static void handleAdd(const vector<string> &tokens, Store &state) {
    if (tokens.size() != 7) {
        fail("ERR_ARG_COUNT");
        return;
    }
    if (!isWord(tokens[1]) || !isWord(tokens[2]) || !isWord(tokens[3])) {
        fail("ERR_WORD");
        return;
    }
    ParseResult cost = parseInteger(tokens[4], 1, MAX_PRICE);
    if (!cost.err.empty()) {
        fail(cost.err);
        return;
    }
    ParseResult price = parseInteger(tokens[5], 1, MAX_PRICE);
    if (!price.err.empty()) {
        fail(price.err);
        return;
    }
    ParseResult stock = parseInteger(tokens[6], 0, MAX_STOCK);
    if (!stock.err.empty()) {
        fail(stock.err);
        return;
    }
    string result = addProduct(state, tokens[1], tokens[2], tokens[3],
                               cost.value, price.value, stock.value);
    if (!result.empty()) {
        fail(result);
        return;
    }
    cout << "OK ADD id=" << tokens[1] << " stock=" << stock.value
         << " cash=" << state.cash << '\n';
}

static void handleUpdate(const vector<string> &tokens, Store &state) {
    if (tokens.size() != 5) {
        fail("ERR_ARG_COUNT");
        return;
    }
    if (!isWord(tokens[1])) {
        fail("ERR_WORD");
        return;
    }
    ParseResult price = parseInteger(tokens[2], 1, MAX_PRICE);
    if (!price.err.empty()) {
        fail(price.err);
        return;
    }
    ParseResult stock = parseInteger(tokens[3], 0, MAX_STOCK);
    if (!stock.err.empty()) {
        fail(stock.err);
        return;
    }
    ParseResult promo = parseInteger(tokens[4], 0, 9000);
    if (!promo.err.empty()) {
        fail(promo.err);
        return;
    }
    string result = updateProduct(state, tokens[1], price.value, stock.value,
                                  promo.value);
    if (!result.empty()) {
        fail(result);
        return;
    }
    cout << "OK UPDATE id=" << tokens[1] << " price=" << price.value
         << " stock=" << stock.value << " promo=" << promo.value
         << " cash=" << state.cash << '\n';
}

static void handleDelete(const vector<string> &tokens, Store &state) {
    if (tokens.size() != 2) {
        fail("ERR_ARG_COUNT");
        return;
    }
    if (!isWord(tokens[1])) {
        fail("ERR_WORD");
        return;
    }
    string result = deleteProduct(state, tokens[1]);
    if (!result.empty()) {
        fail(result);
        return;
    }
    cout << "OK DELETE id=" << tokens[1] << " products="
         << state.products.size() << " cash=" << state.cash << '\n';
}

static void handleAdvance(const vector<string> &tokens, Store &state) {
    if (tokens.size() != 2) {
        fail("ERR_ARG_COUNT");
        return;
    }
    ParseResult days = parseInteger(tokens[1], 1, MAX_DAYS);
    if (!days.err.empty()) {
        fail(days.err);
        return;
    }
    AdvanceSummary summary = advanceDays(state, static_cast<int>(days.value));
    cout << "OK ADVANCE days=" << days.value << " sold=" << summary.sold
         << " revenue=" << summary.revenue << " fees=" << summary.fees
         << " cash=" << state.cash << '\n';
}

static void handleUndo(const vector<string> &tokens, Store &state) {
    if (tokens.size() > 2) {
        fail("ERR_ARG_COUNT");
        return;
    }
    int count = 1;
    if (tokens.size() == 2) {
        ParseResult parsed = parseInteger(tokens[1], 1, MAX_HISTORY);
        if (!parsed.err.empty()) {
            fail(parsed.err);
            return;
        }
        count = static_cast<int>(parsed.value);
    }
    string result = undoLast(state, count);
    if (!result.empty()) {
        fail(result);
        return;
    }
    cout << "OK UNDO reverted=" << count << " cash=" << state.cash
         << " products=" << state.products.size() << '\n';
}

static void handleQuery(const vector<string> &tokens, const Store &state) {
    vector<string> args(tokens.begin() + 1, tokens.end());
    QueryResult result = runQuery(state, args);
    if (!result.err.empty()) {
        fail(result.err);
        return;
    }
    for (const string &line : result.lines) {
        cout << line << '\n';
    }
}

static void runCommand(const vector<string> &tokens, Store &state) {
    const string &command = tokens[0];
    if (command == "INIT") {
        vector<string> args(tokens.begin() + 1, tokens.end());
        handleInit(args, state);
        return;
    }
    if (!state.ready) {
        fail("ERR_NO_INIT");
        return;
    }
    if (command == "ADD") {
        handleAdd(tokens, state);
    } else if (command == "UPDATE") {
        handleUpdate(tokens, state);
    } else if (command == "DELETE") {
        handleDelete(tokens, state);
    } else if (command == "ADVANCE") {
        handleAdvance(tokens, state);
    } else if (command == "UNDO") {
        handleUndo(tokens, state);
    } else if (command == "QUERY") {
        handleQuery(tokens, state);
    } else {
        fail("ERR_UNKNOWN");
    }
}

int main() {
    Store state = emptyStore();
    string line;
    while (getline(cin, line)) {
        vector<string> tokens = splitLine(line);
        if (tokens.empty()) {
            continue;
        }
        if (tokens[0] == "QUIT") {
            if (tokens.size() == 1) {
                break;
            }
            fail("ERR_ARG_COUNT");
            continue;
        }
        runCommand(tokens, state);
    }
    return 0;
}
