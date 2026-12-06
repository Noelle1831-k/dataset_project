#include "app.hpp"

long long compositeScore(const Product &product) {
    long long effective = effectiveRating(product);
    long long review_avg = reviewAvgBp(product);
    long long best = bestPrice(product);
    long long bonus = 1000 - best / 50;
    if (bonus < 0) {
        bonus = 0;
    }
    long long buzz = static_cast<long long>(product.reviews) * 20;
    if (buzz > 2000) {
        buzz = 2000;
    }
    return effective * 4 + review_avg * 3 + buzz + bonus;
}

static bool compareSearch(const Product *left, const Product *right) {
    long long left_rating = effectiveRating(*left);
    long long right_rating = effectiveRating(*right);
    if (left_rating != right_rating) {
        return left_rating > right_rating;
    }
    long long left_price = bestPrice(*left);
    long long right_price = bestPrice(*right);
    if (left_price != right_price) {
        return left_price < right_price;
    }
    return left->id < right->id;
}

static bool compareFilter(const Product *left, const Product *right) {
    long long left_price = bestPrice(*left);
    long long right_price = bestPrice(*right);
    if (left_price != right_price) {
        return left_price < right_price;
    }
    long long left_rating = effectiveRating(*left);
    long long right_rating = effectiveRating(*right);
    if (left_rating != right_rating) {
        return left_rating > right_rating;
    }
    return left->id < right->id;
}

static bool compareTop(const Product *left, const Product *right) {
    long long left_score = compositeScore(*left);
    long long right_score = compositeScore(*right);
    if (left_score != right_score) {
        return left_score > right_score;
    }
    if (left->reviews != right->reviews) {
        return left->reviews > right->reviews;
    }
    long long left_price = bestPrice(*left);
    long long right_price = bestPrice(*right);
    if (left_price != right_price) {
        return left_price < right_price;
    }
    return left->id < right->id;
}

void searchOrder(std::vector<Product *> &pool) {
    std::sort(pool.begin(), pool.end(), compareSearch);
}

void filterOrder(std::vector<Product *> &pool) {
    std::sort(pool.begin(), pool.end(), compareFilter);
}

std::vector<Product *> topProducts(State &state, long long limit, const std::string &category) {
    std::vector<Product *> pool = eligible(state, category);
    std::sort(pool.begin(), pool.end(), compareTop);
    std::vector<Product *> ranked;
    for (std::size_t i = 0; i < pool.size(); ++i) {
        if (static_cast<long long>(i) >= limit) {
            break;
        }
        ranked.push_back(pool[i]);
    }
    return ranked;
}
