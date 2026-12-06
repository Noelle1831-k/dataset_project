#include "app.hpp"

#include <algorithm>

std::string ranking_parse(const std::vector<std::string> &args, std::string &form, int &count) {
    if (args.size() != 2) {
        return "SYNTAX";
    }
    form = args[0];
    if (form != "*" && !valid_form(form)) {
        return "FORM";
    }
    if (!parse_uint(args[1], count) || count < 1 || count > 200) {
        return "RANGE";
    }
    return "";
}

std::vector<Record> ranking_list(const Store &store, const std::string &form, int count) {
    std::vector<Record> selected;
    for (std::size_t pos = 0; pos < store.records.size(); pos += 1) {
        if (form == "*" || store.records[pos].form == form) {
            selected.push_back(store.records[pos]);
        }
    }
    std::sort(selected.begin(), selected.end(), [](const Record &left, const Record &right) {
        if (left.rating != right.rating) {
            return left.rating > right.rating;
        }
        if (left.duration != right.duration) {
            return left.duration < right.duration;
        }
        return left.id < right.id;
    });
    if (count < static_cast<int>(selected.size())) {
        selected.resize(static_cast<std::size_t>(count));
    }
    return selected;
}

std::vector<std::string> ranking_format(const std::vector<Record> &records) {
    std::vector<std::string> lines;
    lines.push_back("TOP " + std::to_string(records.size()));
    for (std::size_t pos = 0; pos < records.size(); pos += 1) {
        const Record &record = records[pos];
        lines.push_back(
            "RANK " + std::to_string(pos + 1) + " " + record.id + " " +
            std::to_string(record.rating) + " " + std::to_string(record.duration));
    }
    return lines;
}
