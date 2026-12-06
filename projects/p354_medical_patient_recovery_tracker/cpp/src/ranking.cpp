#include "app.hpp"

std::vector<Patient> rank_order(const std::vector<Patient> &records,
                                const std::string &field, int direction) {
    std::vector<Patient> out = records;
    std::sort(out.begin(), out.end(), [&](const Patient &a, const Patient &b) {
        long long va = field_value(a, field);
        long long vb = field_value(b, field);
        if (va != vb) {
            if (direction < 0) {
                return va > vb;
            }
            return va < vb;
        }
        return a.id < b.id;
    });
    return out;
}

std::vector<Patient> top_k(Store &store, long long k, const std::string &field) {
    std::vector<Patient> pool = store_records(store);
    if (pool.empty()) {
        return pool;
    }
    std::vector<Patient> ranked = rank_order(pool, field, -1);
    long long limit = k;
    if (limit > static_cast<long long>(ranked.size())) {
        limit = static_cast<long long>(ranked.size());
    }
    if (limit < 0) {
        limit = 0;
    }
    std::vector<Patient> out;
    for (long long i = 0; i < limit; i++) {
        out.push_back(ranked[static_cast<size_t>(i)]);
    }
    return out;
}

std::string run_rank(Store &store, const std::vector<std::string> &args) {
    if (args.size() != 2) {
        return "ERR ARGS";
    }
    long long k = 0;
    if (!to_int(args[0], k)) {
        return "ERR ARGS";
    }
    if (k < 0) {
        return "ERR RANGE";
    }
    if (!valid_num_field(args[1])) {
        return "ERR FIELD";
    }
    std::vector<Patient> picked = top_k(store, k, args[1]);
    if (picked.empty()) {
        return "NONE";
    }
    std::string out;
    for (size_t i = 0; i < picked.size(); i++) {
        if (i > 0) {
            out += "\n";
        }
        out += picked[i].id + " ";
        out += std::to_string(field_value(picked[i], args[1]));
    }
    return out;
}

std::vector<Patient> bottom_k(Store &store, long long k, const std::string &field) {
    std::vector<Patient> ranked = rank_order(store_records(store), field, 1);
    long long limit = k;
    if (limit > static_cast<long long>(ranked.size())) {
        limit = static_cast<long long>(ranked.size());
    }
    if (limit < 0) {
        limit = 0;
    }
    std::vector<Patient> out;
    for (long long i = 0; i < limit; i++) {
        out.push_back(ranked[static_cast<size_t>(i)]);
    }
    return out;
}
