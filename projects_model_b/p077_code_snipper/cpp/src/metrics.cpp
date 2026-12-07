#include "common.hpp"

using namespace std;
using namespace engine;

string engine::format_snippet(const Snippet &snippet) {
    const string tags = snippet.tags.empty() ? "-" : snippet.tags;
    return "SNIP id=" + to_string(snippet.ident) + " lang=" + snippet.lang +
        " quality=" + to_string(snippet.quality) + " lines=" + to_string(snippet.lines) +
        " title=" + snippet.title + " tags=" + tags;
}

string engine::format_rank(size_t position, const Snippet &snippet) {
    return "RANK pos=" + to_string(position) + " id=" + to_string(snippet.ident) +
        " quality=" + to_string(snippet.quality) + " lines=" + to_string(snippet.lines) +
        " title=" + snippet.title;
}

string engine::report_summary(const vector<Snippet> &items, const optional<string> &lang) {
    vector<int> qualities;
    set<string> languages;
    set<string> tags;
    long long total = 0;
    long long low = 0;
    long long high = 0;
    for (const Snippet &snippet : items) {
        qualities.push_back(snippet.quality);
        total += snippet.quality;
        if (snippet.quality < 40) ++low;
        if (snippet.quality >= 75) ++high;
        languages.insert(snippet.lang);
        for (const string &tag : tag_list(snippet)) tags.insert(tag);
    }
    sort(qualities.begin(), qualities.end());
    const size_t count = qualities.size();
    i64 average = 0;
    i64 median = 0;
    i64 p90 = 0;
    if (count > 0) {
        average = total / static_cast<i64>(count);
        const size_t middle = count / 2;
        if (count % 2 == 1) median = qualities[middle];
        else median = (static_cast<i64>(qualities[middle - 1]) + qualities[middle]) / 2;
        const size_t rank = static_cast<size_t>((90 * static_cast<i64>(count) + 99) / 100);
        p90 = qualities[rank - 1];
    }
    string output = "REPORT total=" + to_string(count) + " langs=" + to_string(languages.size()) +
        " tags=" + to_string(tags.size()) + " avg_q=" + to_string(average) +
        " median_q=" + to_string(median) + " p90_q=" + to_string(p90) +
        " low=" + to_string(low) + " high=" + to_string(high);
    if (lang) output += " lang=" + lang.value();
    return output;
}
