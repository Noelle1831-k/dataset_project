#include "common.hpp"

namespace engine {

const char *statusName(Status status) {
    switch (status) {
        case Status::Ok: return "OK";
        case Status::BadArg: return "BAD_ARG";
        case Status::DupId: return "DUP_ID";
        case Status::NotFound: return "NOT_FOUND";
        case Status::Empty: return "EMPTY_JOURNAL";
        case Status::Budget: return "BUDGET";
        case Status::NoMatch: return "NO_MATCH";
        case Status::Internal: return "INTERNAL";
    }
    return "INTERNAL";
}

i64 Dish::value() const {
    return (rating * 100000) / (price + 250 * prep + 1);
}

Dish Dish::clone() const {
    return *this;
}

std::string Dish::render(int rank) const {
    std::ostringstream out;
    if (rank >= 0) {
        out << "RESULT rank=" << rank << ' ';
    }
    out << "id=" << id << " restaurant=" << restaurant << " price=" << price
        << " rating=" << rating << " prep=" << prep << " cuisine=" << cuisine
        << " diet=" << diet << " active=" << active << " value=" << value();
    return out.str();
}

Plan Plan::clone() const {
    return *this;
}

namespace domain {

bool buildDish(const std::map<std::string, std::string> &pairs, Dish &out) {
    const std::vector<std::string> fields = {
        "id", "restaurant", "price", "rating", "prep", "cuisine", "diet"};
    for (const std::string &field : fields) {
        if (pairs.count(field) == 0) {
            return false;
        }
    }
    Dish dish;
    if (!lexer::decodeToken(pairs.at("id"), 1, 16, dish.id) ||
        !lexer::decodeToken(pairs.at("restaurant"), 1, 20, dish.restaurant) ||
        !lexer::decodeToken(pairs.at("cuisine"), 1, 20, dish.cuisine) ||
        !lexer::decodeToken(pairs.at("diet"), 1, 20, dish.diet)) {
        return false;
    }
    if (!lexer::decodeInt(pairs.at("price"), kMinPrice, kMaxPrice, dish.price) ||
        !lexer::decodeInt(pairs.at("rating"), kMinRating, kMaxRating, dish.rating) ||
        !lexer::decodeInt(pairs.at("prep"), kMinPrep, kMaxPrep, dish.prep)) {
        return false;
    }
    dish.active = 1;
    out = dish;
    return true;
}

bool isPremium(const Dish &dish) {
    return dish.active == 1 && dish.rating >= kPremiumRating && dish.price <= kPremiumPrice;
}

}  // namespace domain
}  // namespace engine
