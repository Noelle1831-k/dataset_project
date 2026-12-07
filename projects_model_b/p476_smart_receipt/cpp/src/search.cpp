#include "common.hpp"

using namespace std;
using namespace engine;

Status engine::srchFilter(const Registry &registry, const Fields &fields,
                          Selection &out) {
    const vector<string> allowed = {"category", "min", "max", "sort", "order", "top"};
    for (const auto &entry : fields) {
        if (find(allowed.begin(), allowed.end(), entry.first) == allowed.end()) {
            return Status::BadArg;
        }
    }
    string category;
    bool hasCategory = fields.count("category") != 0;
    if (hasCategory) {
        Status status = lexCategory(fields.at("category"), category);
        if (status != Status::Ok) {
            return status;
        }
    }
    i64 minimum = 0;
    i64 maximum = MAX_AMOUNT;
    Status status = Status::Ok;
    if (fields.count("min") != 0) {
        status = lexParseInt(fields.at("min"), 0, MAX_AMOUNT, minimum);
    }
    if (status == Status::Ok && fields.count("max") != 0) {
        status = lexParseInt(fields.at("max"), 0, MAX_AMOUNT, maximum);
    }
    string sortKey = "id";
    string order = "asc";
    i64 limit = -1;
    if (status == Status::Ok && fields.count("sort") != 0) {
        status = lexSort(fields.at("sort"), sortKey);
    }
    if (status == Status::Ok && fields.count("order") != 0) {
        status = lexOrder(fields.at("order"), order);
    }
    if (status == Status::Ok && fields.count("top") != 0) {
        status = lexParseInt(fields.at("top"), 0, 1000, limit);
    }
    if (status != Status::Ok) {
        return status;
    }

    out.rows.clear();
    for (const Receipt *receipt : registry.values()) {
        if (hasCategory && receipt->category != category) {
            continue;
        }
        if (receipt->amount < minimum || receipt->amount > maximum) {
            continue;
        }
        out.rows.push_back(receipt);
    }

    bool descending = order == "desc";
    if (sortKey == "id") {
        stable_sort(out.rows.begin(), out.rows.end(),
                    [descending](const Receipt *left, const Receipt *right) {
                        return descending ? left->id > right->id : left->id < right->id;
                    });
    } else {
        stable_sort(out.rows.begin(), out.rows.end(),
                    [](const Receipt *left, const Receipt *right) {
                        return left->id < right->id;
                    });
        stable_sort(out.rows.begin(), out.rows.end(),
                    [sortKey, descending](const Receipt *left, const Receipt *right) {
                        if (sortKey == "amount") {
                            if (left->amount == right->amount) return false;
                            return descending ? left->amount > right->amount
                                              : left->amount < right->amount;
                        }
                        if (sortKey == "date") {
                            if (left->date == right->date) return false;
                            return descending ? left->date > right->date
                                              : left->date < right->date;
                        }
                        if (left->merchant == right->merchant) return false;
                        return descending ? left->merchant > right->merchant
                                          : left->merchant < right->merchant;
                    });
    }
    if (limit >= 0 && static_cast<size_t>(limit) < out.rows.size()) {
        out.rows.resize(static_cast<size_t>(limit));
    }
    return Status::Ok;
}
