#include "app.hpp"

static const int CATEGORY_ORDER[5] = {0, 1, 2, 4, 3};

std::vector<std::string> cmd_stats(Store &store, History &,
                                   const std::vector<std::string> &tokens) {
    if (tokens.size() != 1) {
        return std::vector<std::string>{"ERR ARGS"};
    }
    std::vector<Experience *> live;
    for (std::size_t i = 0; i < store.exps.size(); i += 1) {
        if (store.exps[i].active) {
            live.push_back(&store.exps[i]);
        }
    }
    std::size_t n = live.size();
    long long seats = 0;
    long long booked = 0;
    long long total_cost = 0;
    long long rating_sum = 0;
    std::vector<long long> costs;
    for (std::size_t i = 0; i < live.size(); i += 1) {
        seats += live[i]->seats;
        booked += live[i]->booked;
        total_cost += live[i]->cost;
        rating_sum += live[i]->rating;
        costs.push_back(live[i]->cost);
    }
    std::sort(costs.begin(), costs.end());
    long long median = 0;
    long long mean_cost = 0;
    long long avg_rating = 0;
    if (n > 0) {
        median = costs[(n - 1) / 2];
        mean_cost = total_cost / static_cast<long long>(n);
        avg_rating = rating_sum / static_cast<long long>(n);
    }
    long long util_bp = seats > 0 ? booked * 10000 / seats : 0;
    long long revenue = 0;
    long long cat_rev[5] = {0, 0, 0, 0, 0};
    for (std::size_t i = 0; i < store.books.size(); i += 1) {
        Booking *book = &store.books[i];
        if (!book->active) {
            continue;
        }
        revenue += book->cost;
        Experience *exp = store.find(book->eid);
        if (exp != NULL) {
            int idx = category_index(exp->cat);
            if (idx >= 0) {
                cat_rev[idx] += book->cost;
            }
        }
    }
    std::string top = "none";
    long long best = 0;
    for (int i = 0; i < 5; i += 1) {
        int idx = CATEGORY_ORDER[i];
        if (cat_rev[idx] > best) {
            best = cat_rev[idx];
            top = CATEGORY_NAMES[idx];
        }
    }
    std::vector<std::string> lines;
    lines.push_back("STATS n=" + std::to_string(n) + " seats=" +
                    std::to_string(seats) + " booked=" + std::to_string(booked) +
                    " revenue=" + std::to_string(revenue) + " mean_cost=" +
                    std::to_string(mean_cost) + " median_cost=" +
                    std::to_string(median) + " util_bp=" + std::to_string(util_bp) +
                    " avg_rating=" + std::to_string(avg_rating) + " top=" + top);
    return lines;
}
