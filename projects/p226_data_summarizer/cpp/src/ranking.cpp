#include "app.hpp"

namespace dsx {

namespace {

bool compareRecords(const Record &left, const Record &right) {
    if (left.value != right.value) {
        return left.value > right.value;
    }
    return left.rid < right.rid;
}

}  // namespace

std::string doRank(Store &store, const std::vector<std::string> &tokens) {
    if (tokens.size() != 3 && tokens.size() != 4) {
        return "ERR SYNTAX";
    }
    const std::string &name = tokens[1];
    if (!isIdent(name)) {
        return "ERR BAD_ARG";
    }
    Dataset *dataset = store.find(name);
    if (dataset == nullptr) {
        return "ERR NO_DS";
    }
    int limit = 0;
    if (!parseUint(tokens[2], limit) || limit == 0) {
        return "ERR BAD_ARG";
    }
    std::string group;
    bool filtered = false;
    if (tokens.size() == 4) {
        group = tokens[3];
        if (!isIdent(group)) {
            return "ERR BAD_ARG";
        }
        filtered = true;
    }
    std::vector<Record> rows = matching(*dataset, group, filtered);
    std::sort(rows.begin(), rows.end(), compareRecords);
    if (limit < static_cast<int>(rows.size())) {
        rows.resize(static_cast<std::size_t>(limit));
    }
    std::string output = "OK RANK " + std::to_string(rows.size());
    for (std::size_t index = 0; index < rows.size(); index += 1) {
        output += "\nRANK " + std::to_string(index + 1) + " " +
                  std::to_string(rows[index].rid) + " " + rows[index].name +
                  " " + std::to_string(rows[index].value);
    }
    output += "\nEND";
    return output;
}

}  // namespace dsx
