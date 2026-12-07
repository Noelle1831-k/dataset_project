#include "app.hpp"

static bool savedBetter(const Image &left, const Image &right) {
    if (left.saved != right.saved) {
        return left.saved > right.saved;
    }
    return left.image_id < right.image_id;
}

std::vector<Image> doneRows(const State &state) {
    std::vector<Image> rows;
    std::map<int, Image>::const_iterator it;
    for (it = state.images.begin(); it != state.images.end(); ++it) {
        if (it->second.status == "DONE") {
            rows.push_back(it->second);
        }
    }
    std::sort(rows.begin(), rows.end(), savedBetter);
    return rows;
}

std::vector<std::string> rankLines(const State &state, long long limit) {
    if (limit < 1) {
        throw CliError("BAD_K");
    }
    std::vector<Image> rows = doneRows(state);
    if (rows.empty()) {
        throw CliError("NO_DATA");
    }
    std::size_t count = static_cast<std::size_t>(limit);
    if (count > rows.size()) {
        count = rows.size();
    }
    std::vector<std::string> lines;
    std::ostringstream header;
    header << "RANK " << count;
    lines.push_back(header.str());
    for (std::size_t i = 0; i < count; i += 1) {
        long long ratio = rows[i].out_bytes * 10000 / sourceBytes(rows[i]);
        std::ostringstream row;
        row << "R " << (i + 1) << " " << rows[i].image_id << " "
            << rows[i].saved << " " << ratio;
        lines.push_back(row.str());
    }
    return lines;
}

std::pair<int, long long> bestSaved(const State &state) {
    std::vector<Image> rows = doneRows(state);
    if (rows.empty()) {
        return std::make_pair(0, 0LL);
    }
    return std::make_pair(rows[0].image_id, rows[0].saved);
}
