#include "app.hpp"

std::string addProduct(State &state, const std::vector<std::string> &tokens) {
    if (!requireArity(tokens, 7)) {
        return "ERR ARGS";
    }
    std::string error;
    long long price = parseBounded(tokens[4], 0, MAX_PRICE, error);
    if (!error.empty()) {
        return error;
    }
    long long rating = parseBounded(tokens[5], 0, MAX_RATING, error);
    if (!error.empty()) {
        return error;
    }
    long long stock = parseBounded(tokens[6], 0, MAX_STOCK, error);
    if (!error.empty()) {
        return error;
    }
    if (hasProduct(state, tokens[1])) {
        return "ERR DUP";
    }
    record(state, "ADD", tokens[1], nullptr);
    Product product = makeProduct(tokens[1], tokens[2], tokens[3], price,
                                  static_cast<int>(rating), static_cast<int>(stock));
    putProduct(state, tokens[1], product);
    return "OK ADD " + tokens[1];
}

std::string applyReview(State &state, const std::vector<std::string> &tokens) {
    if (!requireArity(tokens, 3)) {
        return "ERR ARGS";
    }
    Product *product = getProduct(state, tokens[1]);
    if (product == nullptr) {
        return "ERR NOTFOUND";
    }
    std::string error;
    int stars = 0;
    if (!parseStars(tokens[2], stars, error)) {
        return error;
    }
    record(state, "REVIEW", tokens[1], product);
    product->reviews += 1;
    product->review_sum += stars;
    return "OK REVIEW " + tokens[1] + " " + std::to_string(product->reviews) + " " +
           std::to_string(reviewAvgBp(*product));
}

std::string applyOffer(State &state, const std::vector<std::string> &tokens) {
    if (!requireArity(tokens, 4)) {
        return "ERR ARGS";
    }
    Product *product = getProduct(state, tokens[1]);
    if (product == nullptr) {
        return "ERR NOTFOUND";
    }
    std::string error;
    long long price = parseBounded(tokens[3], 0, MAX_PRICE, error);
    if (!error.empty()) {
        return error;
    }
    record(state, "OFFER", tokens[1], product);
    product->offers[tokens[2]] = price;
    long long best = bestPrice(*product);
    return "OK OFFER " + tokens[1] + " " + tokens[2] + " " + std::to_string(best) + " " +
           std::to_string(worstPrice(*product) - best);
}

std::string applyUpdate(State &state, const std::vector<std::string> &tokens) {
    if (!requireArity(tokens, 4)) {
        return "ERR ARGS";
    }
    Product *product = getProduct(state, tokens[1]);
    if (product == nullptr) {
        return "ERR NOTFOUND";
    }
    const std::string &field = tokens[2];
    const std::string &text = tokens[3];
    std::string error;
    long long numeric = 0;
    bool numeric_field = true;
    if (field == "price") {
        numeric = parseBounded(text, 0, MAX_PRICE, error);
    } else if (field == "rating") {
        numeric = parseBounded(text, 0, MAX_RATING, error);
    } else if (field == "stock") {
        numeric = parseBounded(text, 0, MAX_STOCK, error);
    } else if (field == "name" || field == "category") {
        numeric_field = false;
    } else {
        return "ERR FIELD";
    }
    if (numeric_field && !error.empty()) {
        return error;
    }
    record(state, "UPDATE", tokens[1], product);
    std::string rendered = text;
    if (field == "name") {
        product->name = text;
    } else if (field == "category") {
        product->category = text;
    } else if (field == "price") {
        product->price = numeric;
        rendered = std::to_string(numeric);
    } else if (field == "rating") {
        product->rating = static_cast<int>(numeric);
        rendered = std::to_string(numeric);
    } else {
        product->stock = static_cast<int>(numeric);
        rendered = std::to_string(numeric);
    }
    return "OK UPDATE " + tokens[1] + " " + field + " " + rendered;
}

std::string applyDelete(State &state, const std::vector<std::string> &tokens) {
    if (!requireArity(tokens, 2)) {
        return "ERR ARGS";
    }
    Product *product = getProduct(state, tokens[1]);
    if (product == nullptr) {
        return "ERR NOTFOUND";
    }
    record(state, "DEL", tokens[1], product);
    dropProduct(state, tokens[1]);
    return "OK DEL " + tokens[1];
}
