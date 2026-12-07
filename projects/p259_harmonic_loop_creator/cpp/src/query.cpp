#include "app.hpp"

using namespace std;

bool visibleBounds(const Store &store, int low, int high, int &first, int &last) {
    int count = static_cast<int>(store.steps.size());
    last = high < count ? high : count - 1;
    if (low > last) {
        return false;
    }
    first = low;
    return true;
}

string formatRow(const Store &store, int index) {
    const Step &step = store.steps[static_cast<size_t>(index)];
    return to_string(index) + " " + step.id + " " + noteName(step.root, store.shift) + " " +
           step.quality + " " + to_string(step.beats) + " " + to_string(step.velocity);
}

vector<string> listRange(Store &store, const vector<string> &args) {
    if (args.size() != 2) {
        return {"ERR ARGS"};
    }
    int low = 0;
    int high = 0;
    if (!parseInteger(args[0], 0, 63, low) || !parseInteger(args[1], 0, 63, high)) {
        return {"ERR RANGE"};
    }
    if (low > high) {
        return {"ERR RANGE"};
    }
    vector<string> rows;
    int first = 0;
    int last = 0;
    if (visibleBounds(store, low, high, first, last)) {
        for (int index = first; index <= last; index += 1) {
            rows.push_back(formatRow(store, index));
        }
    }
    vector<string> out;
    out.push_back("LIST " + to_string(rows.size()));
    for (const string &row : rows) {
        out.push_back(row);
    }
    out.push_back("END");
    return out;
}
