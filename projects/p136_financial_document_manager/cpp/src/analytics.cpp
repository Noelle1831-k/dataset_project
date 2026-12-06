#include "app.hpp"

static int medianValue(const std::vector<int> &amounts) {
    int count = static_cast<int>(amounts.size());
    if (count == 0) {
        return 0;
    }
    int middle = count / 2;
    if (count % 2 == 1) {
        return amounts[middle];
    }
    return (amounts[middle - 1] + amounts[middle]) / 2;
}

std::string statsDocuments(Store &store, const std::vector<std::string> &args) {
    if (args.size() != 1u) {
        return "ERR SYNTAX";
    }
    bool isAll = false;
    DocType dtype = DocType::Invoice;
    if (!parseTypeOrAll(args[0], isAll, dtype)) {
        return "ERR ARG";
    }
    std::vector<int> amounts;
    int active = 0;
    int expired = 0;
    long long total = 0;
    for (const Document &doc : store.docs) {
        if (!isAll && doc.dtype != dtype) {
            continue;
        }
        amounts.push_back(doc.amount);
        total += doc.amount;
        if (doc.status() == "ACTIVE") {
            active += 1;
        } else {
            expired += 1;
        }
    }
    int count = static_cast<int>(amounts.size());
    if (count == 0) {
        return "STATS 0 0 0 0 0 0 0 0";
    }
    std::sort(amounts.begin(), amounts.end());
    long long mean = total / count;
    int median = medianValue(amounts);
    int largest = amounts[count - 1];
    int smallest = amounts[0];
    return "STATS " + std::to_string(count) + " " + std::to_string(total) + " " +
           std::to_string(mean) + " " + std::to_string(median) + " " +
           std::to_string(active) + " " + std::to_string(expired) + " " +
           std::to_string(largest) + " " + std::to_string(smallest);
}
