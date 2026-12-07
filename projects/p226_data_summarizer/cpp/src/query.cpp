#include "app.hpp"

namespace dsx {

std::vector<Record> matching(const Dataset &dataset, const std::string &group,
                             bool filtered) {
    if (!filtered) {
        return dataset.records;
    }
    std::vector<Record> selected;
    for (std::size_t index = 0; index < dataset.records.size(); index += 1) {
        if (dataset.records[index].group == group) {
            selected.push_back(dataset.records[index]);
        }
    }
    return selected;
}

std::string formatRow(const Record &record) {
    return "ROW " + std::to_string(record.rid) + " " + record.name + " " +
           record.group + " " + std::to_string(record.value);
}

std::string doList(Store &store, const std::vector<std::string> &tokens) {
    if (tokens.size() != 2 && tokens.size() != 3) {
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
    std::string group;
    bool filtered = false;
    if (tokens.size() == 3) {
        group = tokens[2];
        if (!isIdent(group)) {
            return "ERR BAD_ARG";
        }
        filtered = true;
    }
    std::vector<Record> rows = matching(*dataset, group, filtered);
    std::string output = "OK LIST " + std::to_string(rows.size());
    for (std::size_t index = 0; index < rows.size(); index += 1) {
        output += "\n" + formatRow(rows[index]);
    }
    output += "\nEND";
    return output;
}

}  // namespace dsx
