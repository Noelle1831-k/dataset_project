#include "app.hpp"

int expect_of(const std::vector<int> &args) {
    long long acc = 0;
    for (size_t i = 0; i < args.size(); i++) {
        int v = args[i];
        int av = v >= 0 ? v : -v;
        int sign = v >= 0 ? 1 : 0;
        acc = (acc * 131 + av + sign * 3 + 7) % MODULUS;
    }
    long long t = acc;
    int steps = 0;
    while (t > 0) {
        acc = (acc + (t % 10)) % MODULUS;
        t /= 10;
        steps++;
        if (steps >= 5) {
            break;
        }
    }
    return static_cast<int>(acc);
}

Suite *store_find(Store &store, const std::string &name) {
    for (size_t i = 0; i < store.suites.size(); i++) {
        if (store.suites[i].name == name) {
            return &store.suites[i];
        }
    }
    return nullptr;
}

bool store_put(Store &store, const Suite &suite) {
    if (static_cast<int>(store.suites.size()) >= MAX_SUITES) {
        return false;
    }
    store.suites.push_back(suite);
    return true;
}

Case *suite_find(Suite &suite, const std::string &cid) {
    for (size_t i = 0; i < suite.cases.size(); i++) {
        if (suite.cases[i].cid == cid) {
            return &suite.cases[i];
        }
    }
    return nullptr;
}
