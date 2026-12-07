#include "common.hpp"

#include <cctype>

using namespace std;
using namespace engine;

namespace {

bool compare_sku(const Product* left, const Product* right) {
    return left->sku < right->sku;
}

vector<const Product*> collect(const StoreState& state) {
    vector<const Product*> rows;
    rows.reserve(state.products.size());
    for (const auto& entry : state.products) {
        rows.push_back(&entry.second);
    }
    return rows;
}

}  // namespace

FilterCriteria engine::parse_filter(
    const unordered_map<string, string>& fields) {
    const vector<string> allowed = {"min_price", "max_price", "min_stock",
                                    "max_stock", "sort", "limit"};
    allow_only(fields, allowed);
    FilterCriteria criteria;
    auto number = [&fields](const string& key, i64 fallback) {
        if (fields.count(key) == 0) {
            return fallback;
        }
        return decode_nonnegative(fields.at(key));
    };
    criteria.min_price = number("min_price", 0);
    criteria.max_price = number("max_price", 1000000000000000LL);
    criteria.min_stock = number("min_stock", 0);
    criteria.max_stock = number("max_stock", 1000000000000000LL);
    if (criteria.min_price > criteria.max_price ||
        criteria.min_stock > criteria.max_stock) {
        throw Fault(Status::Range, "ERR RANGE");
    }
    criteria.sort = fields.count("sort") == 0 ? "sku" : fields.at("sort");
    transform(criteria.sort.begin(), criteria.sort.end(), criteria.sort.begin(),
              [](unsigned char ch) { return static_cast<char>(tolower(ch)); });
    const vector<string> modes = {"sku", "price", "stock", "sold", "margin"};
    if (find(modes.begin(), modes.end(), criteria.sort) == modes.end()) {
        throw Fault(Status::BadArg, "ERR ARG");
    }
    criteria.limit = number("limit", 10);
    if (criteria.limit < 1 || criteria.limit > 100) {
        throw Fault(Status::BadArg, "ERR ARG");
    }
    return criteria;
}

vector<const Product*> engine::filter_products(const StoreState& state,
                                                const FilterCriteria& criteria,
                                                i64& matched) {
    if (!state.initialized) {
        throw Fault(Status::State, "ERR STATE");
    }
    vector<const Product*> rows;
    for (const auto& entry : state.products) {
        const Product& item = entry.second;
        if (item.price < criteria.min_price ||
            item.price > criteria.max_price) {
            continue;
        }
        if (item.stock < criteria.min_stock ||
            item.stock > criteria.max_stock) {
            continue;
        }
        rows.push_back(&item);
    }
    if (criteria.sort == "price") {
        sort(rows.begin(), rows.end(), [](const Product* left, const Product* right) {
            if (left->price != right->price) {
                return left->price < right->price;
            }
            return compare_sku(left, right);
        });
    } else if (criteria.sort == "stock") {
        sort(rows.begin(), rows.end(), [](const Product* left, const Product* right) {
            if (left->stock != right->stock) {
                return left->stock > right->stock;
            }
            return compare_sku(left, right);
        });
    } else if (criteria.sort == "sold") {
        sort(rows.begin(), rows.end(), [](const Product* left, const Product* right) {
            if (left->sold != right->sold) {
                return left->sold > right->sold;
            }
            return compare_sku(left, right);
        });
    } else if (criteria.sort == "margin") {
        sort(rows.begin(), rows.end(), [](const Product* left, const Product* right) {
            if (left->margin != right->margin) {
                return left->margin > right->margin;
            }
            return compare_sku(left, right);
        });
    } else {
        sort(rows.begin(), rows.end(), compare_sku);
    }
    matched = static_cast<i64>(rows.size());
    if (static_cast<i64>(rows.size()) > criteria.limit) {
        rows.resize(static_cast<size_t>(criteria.limit));
    }
    return rows;
}

vector<const Product*> engine::top_products(const StoreState& state, i64 count) {
    vector<const Product*> rows = collect(state);
    sort(rows.begin(), rows.end(), [](const Product* left, const Product* right) {
        if (left->margin != right->margin) {
            return left->margin > right->margin;
        }
        if (left->revenue != right->revenue) {
            return left->revenue > right->revenue;
        }
        return compare_sku(left, right);
    });
    if (static_cast<i64>(rows.size()) > count) {
        rows.resize(static_cast<size_t>(count));
    }
    return rows;
}
