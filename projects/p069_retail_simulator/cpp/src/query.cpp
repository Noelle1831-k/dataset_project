#include "app.hpp"

using namespace std;

static string formatRow(const Product &product) {
    return "P id=" + product.id + " name=" + product.name
        + " category=" + product.category + " stock=" + to_string(product.stock)
        + " price=" + to_string(product.price)
        + " eff=" + to_string(effectivePrice(product))
        + " promo=" + to_string(product.promo)
        + " sold=" + to_string(product.sold)
        + " revenue=" + to_string(product.revenue)
        + " profit=" + to_string(productProfit(product));
}

static bool idLess(const Product *left, const Product *right) {
    return left->id < right->id;
}

static vector<const Product *> selectRows(const Store &store,
                                          const string &category,
                                          long long maxPrice) {
    vector<const Product *> rows;
    for (const Product &product : store.products) {
        if (category != "*" && product.category != category) {
            continue;
        }
        if (maxPrice >= 0 && product.price > maxPrice) {
            continue;
        }
        rows.push_back(&product);
    }
    sort(rows.begin(), rows.end(), idLess);
    return rows;
}

static vector<const Product *> searchRows(const Store &store, const string &term) {
    vector<const Product *> rows;
    for (const Product &product : store.products) {
        if (product.id.find(term) != string::npos
            || product.name.find(term) != string::npos) {
            rows.push_back(&product);
        }
    }
    sort(rows.begin(), rows.end(), idLess);
    return rows;
}

vector<string> formatRows(const vector<const Product *> &rows) {
    vector<string> lines;
    for (const Product *product : rows) {
        lines.push_back(formatRow(*product));
    }
    lines.push_back("DONE count=" + to_string(lines.size()));
    return lines;
}

QueryResult runQuery(const Store &store, const vector<string> &args) {
    QueryResult result;
    if (args.empty()) {
        result.err = "ERR ARG_COUNT";
        return result;
    }
    const string &mode = args[0];
    if (mode == "ALL") {
        if (args.size() != 1) {
            result.err = "ERR ARG_COUNT";
            return result;
        }
        result.lines = formatRows(selectRows(store, "*", -1));
        return result;
    }
    if (mode == "FILTER") {
        if (args.size() != 3) {
            result.err = "ERR ARG_COUNT";
            return result;
        }
        const string &category = args[1];
        if (category != "*" && !isWord(category)) {
            result.err = "ERR_WORD";
            return result;
        }
        ParseResult ceiling = parseInteger(args[2], -1, MAX_PRICE);
        if (!ceiling.err.empty()) {
            result.err = ceiling.err;
            return result;
        }
        result.lines = formatRows(selectRows(store, category, ceiling.value));
        return result;
    }
    if (mode == "TOP") {
        if (args.size() < 2 || args.size() > 3) {
            result.err = "ERR ARG_COUNT";
            return result;
        }
        ParseResult count = parseInteger(args[1], 1, 100);
        if (!count.err.empty()) {
            result.err = count.err;
            return result;
        }
        string category = "*";
        if (args.size() == 3) {
            category = args[2];
            if (category != "*" && !isWord(category)) {
                result.err = "ERR_WORD";
                return result;
            }
        }
        vector<RankedProduct> ranked = topProducts(store, static_cast<int>(count.value),
                                                   category);
        for (size_t i = 0; i < ranked.size(); i += 1) {
            const Product &product = *ranked[i].product;
            result.lines.push_back("R rank=" + to_string(i + 1) + " id=" + product.id
                                   + " profit=" + to_string(ranked[i].profit)
                                   + " sold=" + to_string(product.sold));
        }
        result.lines.push_back("DONE count=" + to_string(result.lines.size()));
        return result;
    }
    if (mode == "FIND") {
        if (args.size() != 2) {
            result.err = "ERR ARG_COUNT";
            return result;
        }
        const string &term = args[1];
        if (term.empty() || term.size() > 32) {
            result.err = "ERR_WORD";
            return result;
        }
        result.lines = formatRows(searchRows(store, term));
        return result;
    }
    if (mode == "STATS") {
        if (args.size() != 1) {
            result.err = "ERR ARG_COUNT";
            return result;
        }
        result.lines.push_back(formatStats(store));
        return result;
    }
    result.err = "ERR_MODE";
    return result;
}
