#include "app.hpp"

std::string query_parse(const std::vector<std::string> &args, Filters &filters) {
    filters.has_culture = false;
    filters.has_form = false;
    filters.has_maxdur = false;
    filters.has_minrating = false;
    for (std::size_t pos = 0; pos < args.size(); pos += 1) {
        std::string key;
        std::string value;
        if (!split_filter(args[pos], key, value)) {
            return "FILTER";
        }
        if (key == "culture") {
            if (!valid_name(value)) {
                return "CULTURE";
            }
            filters.has_culture = true;
            filters.culture = value;
        } else if (key == "form") {
            if (!valid_form(value)) {
                return "FORM";
            }
            filters.has_form = true;
            filters.form = value;
        } else if (key == "maxdur") {
            int number = 0;
            if (!parse_uint(value, number) || number > 600) {
                return "DURATION";
            }
            filters.has_maxdur = true;
            filters.maxdur = number;
        } else if (key == "minrating") {
            int number = 0;
            if (!parse_uint(value, number) || number > 100) {
                return "RATING";
            }
            filters.has_minrating = true;
            filters.minrating = number;
        } else {
            return "FILTER";
        }
    }
    return "";
}

bool query_matches(const Record &record, const Filters &filters) {
    if (filters.has_culture && record.culture != filters.culture) {
        return false;
    }
    if (filters.has_form && record.form != filters.form) {
        return false;
    }
    if (filters.has_maxdur && record.duration > filters.maxdur) {
        return false;
    }
    if (filters.has_minrating && record.rating < filters.minrating) {
        return false;
    }
    return true;
}

std::vector<Record> query_list(const Store &store, const Filters &filters) {
    std::vector<Record> selected;
    for (std::size_t pos = 0; pos < store.records.size(); pos += 1) {
        if (query_matches(store.records[pos], filters)) {
            selected.push_back(store.records[pos]);
        }
    }
    for (std::size_t left = 0; left < selected.size(); left += 1) {
        for (std::size_t right = left + 1; right < selected.size(); right += 1) {
            if (selected[right].id < selected[left].id) {
                Record temp = selected[left];
                selected[left] = selected[right];
                selected[right] = temp;
            }
        }
    }
    return selected;
}

std::vector<std::string> query_format(const std::vector<Record> &records) {
    std::vector<std::string> lines;
    lines.push_back("COUNT " + std::to_string(records.size()));
    for (std::size_t pos = 0; pos < records.size(); pos += 1) {
        const Record &record = records[pos];
        lines.push_back(
            "REC " + record.id + " " + record.culture + " " + record.form + " " +
            record.title + " " + std::to_string(record.duration) + " " +
            std::to_string(record.rating));
    }
    return lines;
}
