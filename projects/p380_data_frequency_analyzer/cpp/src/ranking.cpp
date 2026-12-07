#include "app.hpp"

void rankedEntries(const Dataset &ds, std::vector<FreqRow> &entries) {
    long long matched = 0;
    freqTable(ds, false, 0, false, 0, entries, matched);
    int n = (int)entries.size();
    int i = 0;
    while (i < n - 1) {
        int best = i;
        int j = i + 1;
        while (j < n) {
            if (entries[j].count > entries[best].count) {
                best = j;
            } else if (entries[j].count == entries[best].count && entries[j].value < entries[best].value) {
                best = j;
            }
            j += 1;
        }
        if (best != i) {
            FreqRow swap = entries[i];
            entries[i] = entries[best];
            entries[best] = swap;
        }
        i += 1;
    }
}

void printTop(const Dataset &ds, const std::string &name, int count) {
    std::vector<FreqRow> entries;
    rankedEntries(ds, entries);
    int returned = count;
    if (returned > (int)entries.size()) {
        returned = (int)entries.size();
    }
    std::cout << "TOP " << name << " " << returned << std::endl;
    int rank = 1;
    while (rank <= returned) {
        const FreqRow &row = entries[rank - 1];
        std::cout << "r " << rank << " v " << row.value << " c " << row.count << std::endl;
        rank += 1;
    }
}
