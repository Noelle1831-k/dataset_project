#include "common.hpp"

using namespace std;
using namespace engine;

string engine::formatSource(const Source& source) {
    return "SRC id=" + source.id + " title=" + source.title + " category=" + source.category +
           " pages=" + to_string(source.pages) + " quality=" + to_string(source.quality) +
           " highlights=" + to_string(source.spans.size()) +
           " coverage_bp=" + to_string(coverageBp(source.spans, source.pages));
}

i64 engine::medianPages(const vector<i64>& values) {
    if (values.empty()) {
        return 0;
    }
    vector<i64> ordered = values;
    sort(ordered.begin(), ordered.end());
    size_t middle = ordered.size() / 2;
    if (ordered.size() % 2 == 1) {
        return ordered[middle];
    }
    return (ordered[middle - 1] + ordered[middle]) / 2;
}

i64 engine::p90Pages(const vector<i64>& values) {
    if (values.empty()) {
        return 0;
    }
    vector<i64> ordered = values;
    sort(ordered.begin(), ordered.end());
    i64 size = static_cast<i64>(ordered.size());
    i64 rank = (9 * size + 9) / 10;
    i64 index = max<i64>(0, rank - 1);
    return ordered[static_cast<size_t>(index)];
}

vector<string> engine::reportLines(const vector<Source>& records, i64 version) {
    vector<string> lines;
    lines.push_back("OK report version=" + to_string(version));
    i64 count = static_cast<i64>(records.size());
    i64 totalPages = 0;
    i64 totalQuality = 0;
    i64 totalCoverage = 0;
    vector<i64> pages;
    map<string, i64> categories;
    for (const Source& source : records) {
        totalPages += source.pages;
        totalQuality += source.quality;
        totalCoverage += coverageBp(source.spans, source.pages);
        pages.push_back(source.pages);
        string key = lowerAscii(source.category);
        categories[key] += 1;
    }
    string topCategory = "-";
    i64 bestCount = 0;
    for (const auto& entry : categories) {
        if (entry.second > bestCount) {
            bestCount = entry.second;
            topCategory = entry.first;
        }
    }
    string largest = "-";
    if (!records.empty()) {
        const Source* winner = &records[0];
        for (const Source& source : records) {
            if (source.pages > winner->pages ||
                (source.pages == winner->pages && lowerAscii(source.id) < lowerAscii(winner->id))) {
                winner = &source;
            }
        }
        largest = winner->id;
    }
    lines.push_back("records=" + to_string(count));
    lines.push_back("pages_total=" + to_string(totalPages));
    lines.push_back("pages_mean_bp=" + to_string(count > 0 ? totalPages * 1000 / count : 0));
    lines.push_back("pages_median=" + to_string(medianPages(pages)));
    lines.push_back("pages_p90=" + to_string(p90Pages(pages)));
    lines.push_back("quality_mean_bp=" + to_string(count > 0 ? totalQuality * 1000 / count : 0));
    lines.push_back("coverage_mean_bp=" + to_string(count > 0 ? totalCoverage / count : 0));
    lines.push_back("top_category=" + topCategory);
    lines.push_back("largest=" + largest);
    return lines;
}
