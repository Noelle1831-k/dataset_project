#include "app.hpp"

int compareCells(const std::string &rawA, const std::string &rawB, const std::string &ctype, bool desc) {
    bool nullA = rawA == "NULL";
    bool nullB = rawB == "NULL";
    if (nullA || nullB) {
        if (nullA && nullB) {
            return 0;
        }
        return nullA ? 1 : -1;
    }
    bool less = false;
    if (ctype == "str") {
        if (rawA == rawB) {
            return 0;
        }
        less = rawA < rawB;
    } else {
        long long valA = std::strtoll(rawA.c_str(), NULL, 10);
        long long valB = std::strtoll(rawB.c_str(), NULL, 10);
        if (valA == valB) {
            return 0;
        }
        less = valA < valB;
    }
    if (desc) {
        less = !less;
    }
    return less ? -1 : 1;
}

std::vector<int> orderRows(const Dataset &ds, int cidx, bool desc) {
    std::vector<int> indices;
    for (std::size_t idx = 0; idx < ds.rows.size(); idx += 1) {
        indices.push_back(static_cast<int>(idx));
    }
    std::string ctype = ds.cols[cidx].type;
    std::sort(indices.begin(), indices.end(), [&ds, cidx, desc, ctype](int left, int right) {
        int res = compareCells(ds.rows[left].cells[cidx], ds.rows[right].cells[cidx], ctype, desc);
        if (res != 0) {
            return res < 0;
        }
        return left < right;
    });
    return indices;
}

bool parseOrder(const std::string &tok, bool *desc) {
    if (tok == "asc") {
        *desc = false;
        return true;
    }
    if (tok == "desc") {
        *desc = true;
        return true;
    }
    return false;
}

std::string joinIndices(const std::vector<int> &indices) {
    if (indices.empty()) {
        return "-";
    }
    std::string text;
    for (std::size_t idx = 0; idx < indices.size(); idx += 1) {
        if (idx > 0) {
            text += ",";
        }
        text += std::to_string(indices[idx]);
    }
    return text;
}

std::string cmdSort(Store &state, const std::vector<std::string> &args) {
    if (args.size() != 3) {
        return "ERR SYNTAX";
    }
    const std::string &name = args[0];
    const std::string &cname = args[1];
    const std::string &order = args[2];
    if (!validName(name)) {
        return "ERR BAD_NAME";
    }
    Dataset *ds = findDs(state, name);
    if (ds == NULL) {
        return "ERR NO_DS";
    }
    int cidx = findCol(*ds, cname);
    if (cidx < 0) {
        return "ERR NO_COL";
    }
    bool desc = false;
    if (!parseOrder(order, &desc)) {
        return "ERR BAD_ARG";
    }
    std::vector<int> indices = orderRows(*ds, cidx, desc);
    pushHistory(state);
    std::vector<Row> reordered;
    for (std::size_t pos = 0; pos < indices.size(); pos += 1) {
        reordered.push_back(ds->rows[indices[pos]]);
    }
    ds->rows = reordered;
    return "OK SORT " + name + " " + cname + " " + order + " " + joinIndices(indices);
}

std::string cmdTop(Store &state, const std::vector<std::string> &args) {
    if (args.size() != 4) {
        return "ERR SYNTAX";
    }
    const std::string &name = args[0];
    const std::string &cname = args[1];
    const std::string &ktok = args[2];
    const std::string &order = args[3];
    if (!validName(name)) {
        return "ERR BAD_NAME";
    }
    int limit = 0;
    if (!parseIndex(ktok, &limit)) {
        return "ERR BAD_ARG";
    }
    Dataset *ds = findDs(state, name);
    if (ds == NULL) {
        return "ERR NO_DS";
    }
    int cidx = findCol(*ds, cname);
    if (cidx < 0) {
        return "ERR NO_COL";
    }
    bool desc = false;
    if (!parseOrder(order, &desc)) {
        return "ERR BAD_ARG";
    }
    std::vector<int> indices = orderRows(*ds, cidx, desc);
    int picked = limit;
    if (static_cast<std::size_t>(picked) > indices.size()) {
        picked = static_cast<int>(indices.size());
    }
    std::vector<int> sliced(indices.begin(), indices.begin() + picked);
    return "OK TOP " + name + " " + cname + " " + std::to_string(limit) + " " +
        std::to_string(picked) + " " + joinIndices(sliced);
}
