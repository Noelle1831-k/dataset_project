#include "app.hpp"

static bool rowLess(const BinRow &left, const BinRow &right) {
    if (left.count != right.count) {
        return left.count > right.count;
    }
    return left.key < right.key;
}

void buildBins(const std::vector<int> &colors, std::vector<BinAccum> &bins) {
    bins.assign(BIN_COUNT, BinAccum());
    for (int i = 0; i < BIN_COUNT; i += 1) {
        bins[static_cast<size_t>(i)].count = 0;
        bins[static_cast<size_t>(i)].sumRed = 0;
        bins[static_cast<size_t>(i)].sumGreen = 0;
        bins[static_cast<size_t>(i)].sumBlue = 0;
    }
    for (size_t i = 0; i < colors.size(); i += 1) {
        int color = colors[i];
        int key = binId(color);
        BinAccum &bucket = bins[static_cast<size_t>(key)];
        bucket.count += 1;
        bucket.sumRed += redOf(color);
        bucket.sumGreen += greenOf(color);
        bucket.sumBlue += blueOf(color);
    }
}

std::vector<BinRow> rankRows(const std::vector<int> &colors, int limit) {
    std::vector<BinAccum> bins;
    buildBins(colors, bins);
    std::vector<BinRow> rows;
    for (int key = 0; key < BIN_COUNT; key += 1) {
        const BinAccum &bucket = bins[static_cast<size_t>(key)];
        if (bucket.count == 0) {
            continue;
        }
        BinRow row;
        row.count = bucket.count;
        row.key = key;
        row.red = static_cast<int>(bucket.sumRed / bucket.count);
        row.green = static_cast<int>(bucket.sumGreen / bucket.count);
        row.blue = static_cast<int>(bucket.sumBlue / bucket.count);
        rows.push_back(row);
    }
    std::sort(rows.begin(), rows.end(), rowLess);
    if (static_cast<int>(rows.size()) > limit) {
        rows.resize(static_cast<size_t>(limit));
    }
    return rows;
}

std::vector<std::string> cmdPalette(Store &state, const std::vector<std::string> &args,
                                    bool invert) {
    std::vector<std::string> result;
    std::string verb = invert ? "COMP" : "PALETTE";
    if (args.size() != 2) {
        result.push_back("ERR SYNTAX");
        return result;
    }
    std::string ident;
    if (!parseId(args[0], ident)) {
        result.push_back("ERR ARG");
        return result;
    }
    Image *image = findImage(state, ident);
    if (image == NULL) {
        result.push_back("ERR ID");
        return result;
    }
    long long limit = 0;
    if (!parseScalar(args[1], 1, 32, limit)) {
        result.push_back("ERR ARG");
        return result;
    }
    std::vector<int> colors = iterColors(*image);
    std::vector<BinRow> rows = rankRows(colors, static_cast<int>(limit));
    return renderPalette(verb, ident, rows, invert);
}
