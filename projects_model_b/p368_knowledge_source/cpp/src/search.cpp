#include "common.hpp"

using namespace std;
using namespace engine;

vector<Source> engine::matchingSources(const vector<Source>& records, const SearchFilter& filter) {
    vector<Source> selected;
    for (const Source& source : records) {
        if (filter.hasCategory && lowerAscii(source.category) != lowerAscii(filter.category)) {
            continue;
        }
        if (filter.hasMinQuality && source.quality < filter.minQuality) {
            continue;
        }
        if (filter.hasMaxPages && source.pages > filter.maxPages) {
            continue;
        }
        selected.push_back(source);
    }
    return selected;
}

bool engine::compareSources(const Source& left, const Source& right,
                            const string& field, const string& order) {
    i64 leftNumber = 0;
    i64 rightNumber = 0;
    string leftText;
    string rightText;
    if (field == "pages" || field == "quality") {
        leftNumber = field == "pages" ? left.pages : left.quality;
        rightNumber = field == "pages" ? right.pages : right.quality;
    } else if (field == "title") {
        leftText = lowerAscii(left.title);
        rightText = lowerAscii(right.title);
    } else if (field == "category") {
        leftText = lowerAscii(left.category);
        rightText = lowerAscii(right.category);
    } else {
        leftText = lowerAscii(left.id);
        rightText = lowerAscii(right.id);
    }
    bool numeric = field == "pages" || field == "quality";
    bool primaryEqual = numeric ? leftNumber == rightNumber : leftText == rightText;
    if (!primaryEqual) {
        bool less = numeric ? leftNumber < rightNumber : leftText < rightText;
        return order == "asc" ? less : !less;
    }
    if (field == "id") {
        return false;
    }
    string leftId = lowerAscii(left.id);
    string rightId = lowerAscii(right.id);
    return leftId < rightId;
}

vector<Source> engine::searchSources(const vector<Source>& records, const SearchFilter& filter,
                                     const string& sortField, const string& order, i64 limit) {
    vector<Source> ranked = matchingSources(records, filter);
    sort(ranked.begin(), ranked.end(), [&](const Source& left, const Source& right) {
        return compareSources(left, right, sortField, order);
    });
    if (limit >= 0 && static_cast<i64>(ranked.size()) > limit) {
        ranked.resize(static_cast<size_t>(limit));
    }
    return ranked;
}
