#include "app.hpp"
#include <algorithm>
#include <string>
#include <vector>

using namespace std;

int bpsOf(int covered, int total) {
    if (total <= 0) {
        return 0;
    }
    long long scaled = (long long)covered * 10000LL;
    return (int)(scaled / (long long)total);
}

int medianInt(vector<int> values) {
    if (values.empty()) {
        return 0;
    }
    sort(values.begin(), values.end());
    int n = (int)values.size();
    int mid = n / 2;
    if (n % 2 == 1) {
        return values[mid];
    }
    return (values[mid - 1] + values[mid]) / 2;
}

string summaryLine(Store &store) {
    int files = (int)store.fileOrder.size();
    int covered = 0;
    vector<int> perFile;
    for (size_t i = 0; i < store.fileOrder.size(); i++) {
        const string &fid = store.fileOrder[i];
        SourceFile *src = store.getFile(fid);
        int own = store.covered(fid);
        covered += own;
        perFile.push_back(bpsOf(own, src->total));
    }
    int total = (int)store.grandTotal;
    int overall = bpsOf(covered, total);
    int sum = 0;
    int full = 0;
    int empty = 0;
    for (size_t i = 0; i < perFile.size(); i++) {
        sum += perFile[i];
        if (perFile[i] == 10000) {
            full += 1;
        } else if (perFile[i] == 0) {
            empty += 1;
        }
    }
    int mean = (files > 0) ? (sum / files) : 0;
    int median = medianInt(perFile);
    return "STATS files=" + to_string(files) + " covered=" + to_string(covered) + "/" + to_string(total) +
           " bps=" + to_string(overall) + " mean=" + to_string(mean) + " median=" + to_string(median) +
           " full=" + to_string(full) + " empty=" + to_string(empty);
}
