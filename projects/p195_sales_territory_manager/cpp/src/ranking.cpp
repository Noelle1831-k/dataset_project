#include "app.hpp"

namespace rank {

long long attainment(const Terr &item) {
    if (item.quota > 0) {
        return (item.sales * 10000) / item.quota;
    }
    if (item.sales > 0) {
        return 10000;
    }
    return 0;
}

static long long zero_flag(const Terr &item) {
    return item.quota == 0 ? 1 : 0;
}

static bool better(const Terr &a, const Terr &b) {
    long long ba = attainment(a);
    long long bb = attainment(b);
    if (ba != bb) {
        return ba > bb;
    }
    long long za = zero_flag(a);
    long long zb = zero_flag(b);
    if (za != zb) {
        return za < zb;
    }
    return a.tid < b.tid;
}

std::vector<std::string> rank_cmd(Store &st, const std::string &rest) {
    std::vector<std::string> tokens = prs::tokenize(rest);
    if (tokens.size() != 1) {
        return std::vector<std::string>(1, "ERR ARGS");
    }
    long long limit = 0;
    if (!prs::parse_non_negative(tokens[0], limit)) {
        return std::vector<std::string>(1, "ERR ARGS");
    }
    if (limit < 1) {
        return std::vector<std::string>(1, "ERR DOMAIN");
    }
    std::vector<Terr> items = st.terrs;
    std::sort(items.begin(), items.end(), better);
    std::size_t take = items.size();
    if (static_cast<std::size_t>(limit) < take) {
        take = static_cast<std::size_t>(limit);
    }
    std::vector<std::string> out;
    if (take == 0) {
        out.push_back("OK EMPTY");
        return out;
    }
    for (std::size_t i = 0; i < take; i += 1) {
        long long bps = attainment(items[i]);
        out.push_back("RANK " + std::to_string(static_cast<long long>(i + 1)) + " " + items[i].tid + " " + std::to_string(bps) + " " + std::to_string(items[i].sales) + " " + std::to_string(items[i].quota));
    }
    return out;
}

}
