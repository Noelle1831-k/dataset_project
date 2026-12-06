#include "app.hpp"

int complementColor(int packed) {
    int red = 255 - channelOf(packed, 16);
    int green = 255 - channelOf(packed, 8);
    int blue = 255 - channelOf(packed, 0);
    return packColor(red, green, blue);
}

std::vector<std::string> renderPalette(const std::string &verb, const std::string &ident,
                                       const std::vector<BinRow> &rows, bool invert) {
    std::vector<std::string> lines;
    lines.push_back(verb + " " + ident + " " + std::to_string(rows.size()));
    for (size_t i = 0; i < rows.size(); i += 1) {
        const BinRow &row = rows[i];
        int packed = packColor(row.red, row.green, row.blue);
        if (invert) {
            packed = complementColor(packed);
        }
        lines.push_back(hexText(packed) + " " + std::to_string(row.count));
    }
    return lines;
}

std::string statsLine(const Image &image, const std::vector<int> &colors) {
    int filled = static_cast<int>(colors.size());
    if (filled == 0) {
        return "STATS " + image.ident + " 0 0 0 0 0 -1 -1 0";
    }
    std::vector<long long> sums = channelTotals(colors);
    int distinct = distinctCount(colors);
    std::pair<int, int> range = luminanceRange(colors);
    int bins = occupiedBins(colors);
    return "STATS " + image.ident + " " + std::to_string(filled) + " " +
           std::to_string(distinct) + " " +
           std::to_string(sums[0] / filled) + " " + std::to_string(sums[1] / filled) + " " +
           std::to_string(sums[2] / filled) + " " + std::to_string(range.first) + " " +
           std::to_string(range.second) + " " + std::to_string(bins);
}

std::vector<std::string> cmdStats(Store &state, const std::vector<std::string> &args) {
    std::vector<std::string> result;
    if (args.size() != 1) {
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
    std::vector<int> colors = iterColors(*image);
    result.push_back(statsLine(*image, colors));
    return result;
}
