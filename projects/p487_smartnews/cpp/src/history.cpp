#include "app.hpp"

void historyBegin(History &hist, const Catalog &catalog, const std::string &label) {
    if (static_cast<int>(hist.labels.size()) >= HISTORY_LIMIT) {
        hist.labels.erase(hist.labels.begin());
        hist.states.erase(hist.states.begin());
    }
    hist.states.push_back(catalog);
    hist.labels.push_back(label);
}

bool historyAbort(History &hist) {
    if (hist.labels.empty()) {
        return false;
    }
    hist.labels.pop_back();
    hist.states.pop_back();
    return true;
}

int historyDepth(const History &hist) {
    return static_cast<int>(hist.labels.size());
}

std::string historyUndo(History &hist, Catalog &catalog) {
    if (hist.labels.empty()) {
        return "ERR EMPTY";
    }
    std::string label = hist.labels.back();
    hist.labels.pop_back();
    Catalog snapshot = hist.states.back();
    hist.states.pop_back();
    catalog = snapshot;
    return "OK UNDO " + label;
}
