#include "app.hpp"

namespace query {

bool matches(const Record &rec, const std::string &mode) {
    if (mode == "ALL") {
        return true;
    }
    return rec.mode == mode;
}

std::vector<Record> select(const std::vector<Record> &records, const std::string &mode) {
    std::vector<Record> out;
    for (std::size_t i = 0; i < records.size(); i += 1) {
        if (matches(records[i], mode)) {
            out.push_back(records[i]);
        }
    }
    return out;
}

int countMode(const std::vector<Record> &records, const std::string &mode) {
    int total = 0;
    for (std::size_t i = 0; i < records.size(); i += 1) {
        if (matches(records[i], mode)) {
            total += 1;
        }
    }
    return total;
}

}
