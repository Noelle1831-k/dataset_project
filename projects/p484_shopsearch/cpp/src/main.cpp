#include "app.hpp"
#include <iostream>

static void runFilter(State &state, const std::vector<std::string> &tokens,
                      std::vector<std::string> &out) {
    if (!requireArity(tokens, 5)) {
        out.push_back("ERR ARGS");
        return;
    }
    std::string error;
    long long min_price = parseBounded(tokens[2], 0, MAX_PRICE, error);
    if (!error.empty()) {
        out.push_back(error);
        return;
    }
    long long max_price = parseBounded(tokens[3], 0, MAX_PRICE, error);
    if (!error.empty()) {
        out.push_back(error);
        return;
    }
    long long min_rating = parseBounded(tokens[4], 0, MAX_RATING, error);
    if (!error.empty()) {
        out.push_back(error);
        return;
    }
    if (max_price < min_price) {
        out.push_back("ERR RANGE");
        return;
    }
    std::vector<Product *> pool = filterRange(state, tokens[1], min_price, max_price, min_rating);
    filterOrder(pool);
    out.push_back("RESULT " + std::to_string(pool.size()));
    for (std::size_t i = 0; i < pool.size(); ++i) {
        Product *product = pool[i];
        out.push_back(product->id + " " + std::to_string(bestPrice(*product)) + " " +
                      std::to_string(effectiveRating(*product)) + " " + product->category);
    }
}

static void runTop(State &state, const std::vector<std::string> &tokens,
                   std::vector<std::string> &out) {
    if (!requireArity(tokens, 3)) {
        out.push_back("ERR ARGS");
        return;
    }
    std::string error;
    long long limit = parseBounded(tokens[1], 1, 100, error);
    if (!error.empty()) {
        out.push_back(error);
        return;
    }
    std::vector<Product *> pool = topProducts(state, limit, tokens[2]);
    out.push_back("RESULT " + std::to_string(pool.size()));
    for (std::size_t i = 0; i < pool.size(); ++i) {
        out.push_back(std::to_string(i + 1) + " " + pool[i]->id + " " +
                      std::to_string(compositeScore(*pool[i])));
    }
}

static void runOffers(State &state, const std::vector<std::string> &tokens,
                      std::vector<std::string> &out) {
    if (!requireArity(tokens, 2)) {
        out.push_back("ERR ARGS");
        return;
    }
    Product *product = getProduct(state, tokens[1]);
    if (product == nullptr) {
        out.push_back("ERR NOTFOUND");
        return;
    }
    std::vector<OfferRow> rows = offerRows(*product);
    out.push_back("RESULT " + std::to_string(rows.size()));
    for (std::size_t i = 0; i < rows.size(); ++i) {
        out.push_back(rows[i].retailer + " " + std::to_string(rows[i].price));
    }
}

void dispatch(State &state, const std::vector<std::string> &tokens,
              std::vector<std::string> &out) {
    const std::string &command = tokens[0];
    if (command == "ADD") {
        out.push_back(addProduct(state, tokens));
    } else if (command == "REVIEW") {
        out.push_back(applyReview(state, tokens));
    } else if (command == "OFFER") {
        out.push_back(applyOffer(state, tokens));
    } else if (command == "UPDATE") {
        out.push_back(applyUpdate(state, tokens));
    } else if (command == "DEL") {
        out.push_back(applyDelete(state, tokens));
    } else if (command == "UNDO") {
        Snapshot entry;
        if (undo(state, entry)) {
            out.push_back("OK UNDO " + entry.action + " " + entry.id);
        } else {
            out.push_back("ERR EMPTY");
        }
    } else if (command == "SEARCH") {
        if (!requireArity(tokens, 2)) {
            out.push_back("ERR ARGS");
            return;
        }
        std::vector<Product *> pool = search(state, tokens[1]);
        searchOrder(pool);
        out.push_back("RESULT " + std::to_string(pool.size()));
        for (std::size_t i = 0; i < pool.size(); ++i) {
            Product *product = pool[i];
            out.push_back(product->id + " " + product->name + " " + product->category + " " +
                          std::to_string(bestPrice(*product)) + " " +
                          std::to_string(effectiveRating(*product)));
        }
    } else if (command == "FILTER") {
        runFilter(state, tokens, out);
    } else if (command == "TOP") {
        runTop(state, tokens, out);
    } else if (command == "STATS") {
        if (!requireArity(tokens, 2)) {
            out.push_back("ERR ARGS");
            return;
        }
        out.push_back(statsLine(state, tokens[1]));
    } else if (command == "OFFERS") {
        runOffers(state, tokens, out);
    } else {
        out.push_back("ERR CMD");
    }
}

int runEngine() {
    State state = createStore();
    std::vector<std::string> out;
    std::string line;
    while (std::getline(std::cin, line)) {
        std::vector<std::string> tokens = splitTokens(line);
        if (tokens.empty()) {
            continue;
        }
        if (tokens[0] == "QUIT") {
            break;
        }
        dispatch(state, tokens, out);
    }
    for (std::size_t i = 0; i < out.size(); ++i) {
        std::cout << out[i] << "\n";
    }
    return 0;
}

int main() {
    return runEngine();
}
