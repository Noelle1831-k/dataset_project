#include "app.hpp"

using namespace std;

bool compareId(const string &left, const string &right) {
    return left < right;
}

vector<Source> gatherSources(Store &store, const string &category, bool filtered) {
    vector<Source> rows;
    for (size_t i = 0; i < store.sources.size(); i += 1) {
        Source source = store.sources[i];
        if (filtered && source.category != category) {
            continue;
        }
        rows.push_back(source);
    }
    sort(rows.begin(), rows.end(), [](const Source &left, const Source &right) {
        return left.id < right.id;
    });
    return rows;
}

vector<string> listLines(Store &store, const string &category, bool filtered) {
    vector<Source> rows = gatherSources(store, category, filtered);
    vector<string> lines;
    if (rows.empty()) {
        lines.push_back("NONE");
        return lines;
    }
    for (size_t i = 0; i < rows.size(); i += 1) {
        const Source &source = rows[i];
        lines.push_back(source.id + " " + source.category + " " +
                        to_string(source.total) + " " + to_string(source.target));
    }
    return lines;
}

vector<string> showLines(Store &store, const string &id) {
    vector<string> lines;
    if (!validId(id)) {
        lines.push_back("ERR ID");
        return lines;
    }
    Source *source = storeFind(store, id);
    if (source == nullptr) {
        lines.push_back("ERR MISS");
        return lines;
    }
    lines.push_back("SOURCE " + source->id);
    lines.push_back("CATEGORY " + source->category);
    lines.push_back("TOTAL " + to_string(source->total));
    lines.push_back("TARGET " + to_string(source->target));
    lines.push_back("BOOKINGS " + to_string(source->count));
    return lines;
}

vector<string> filterLines(Store &store, const string &category) {
    vector<string> lines;
    if (!validCategory(category)) {
        lines.push_back("ERR CAT");
        return lines;
    }
    return listLines(store, category, true);
}
