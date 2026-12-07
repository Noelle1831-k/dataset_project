#include "app.hpp"

std::string cmdDs(Store &state, const std::vector<std::string> &args) {
    if (args.size() != 2) {
        return "ERR SYNTAX";
    }
    const std::string &name = args[0];
    const std::string &fmt = args[1];
    if (!validName(name)) {
        return "ERR BAD_NAME";
    }
    if (!validFormat(fmt)) {
        return "ERR BAD_FORMAT";
    }
    if (findDs(state, name) != NULL) {
        return "ERR EXISTS";
    }
    if (countDs(state) >= MAX_DS) {
        return "ERR LIMIT";
    }
    pushHistory(state);
    createDs(state, name, fmt);
    return "OK DS " + name + " " + fmt;
}

std::string cmdCol(Store &state, const std::vector<std::string> &args) {
    if (args.size() != 3) {
        return "ERR SYNTAX";
    }
    const std::string &name = args[0];
    const std::string &cname = args[1];
    const std::string &ctype = args[2];
    if (!validName(name) || !validName(cname)) {
        return "ERR BAD_NAME";
    }
    if (!validType(ctype)) {
        return "ERR BAD_TYPE";
    }
    Dataset *ds = findDs(state, name);
    if (ds == NULL) {
        return "ERR NO_DS";
    }
    if (findCol(*ds, cname) >= 0) {
        return "ERR DUP_COL";
    }
    if (static_cast<int>(ds->cols.size()) >= MAX_COLS) {
        return "ERR LIMIT";
    }
    pushHistory(state);
    addCol(*ds, cname, ctype);
    return "OK COL " + name + " " + cname + " " + ctype + " " + std::to_string(ds->cols.size());
}

std::string cmdRow(Store &state, const std::vector<std::string> &args) {
    if (args.empty()) {
        return "ERR SYNTAX";
    }
    const std::string &name = args[0];
    if (!validName(name)) {
        return "ERR BAD_NAME";
    }
    Dataset *ds = findDs(state, name);
    if (ds == NULL) {
        return "ERR NO_DS";
    }
    if (ds->cols.empty()) {
        return "ERR EMPTY";
    }
    if (args.size() - 1 != ds->cols.size()) {
        return "ERR ARITY";
    }
    std::vector<std::string> cells;
    for (std::size_t idx = 0; idx < ds->cols.size(); idx += 1) {
        std::string value;
        if (!coerceCell(args[idx + 1], ds->cols[idx].type, &value)) {
            return "ERR BAD_VALUE";
        }
        cells.push_back(value);
    }
    if (static_cast<int>(ds->rows.size()) >= MAX_ROWS) {
        return "ERR LIMIT";
    }
    pushHistory(state);
    int ridx = addRow(*ds, cells);
    return "OK ROW " + name + " " + std::to_string(ridx);
}

std::string cmdSet(Store &state, const std::vector<std::string> &args) {
    if (args.size() != 4) {
        return "ERR SYNTAX";
    }
    const std::string &name = args[0];
    const std::string &cname = args[2];
    const std::string &raw = args[3];
    if (!validName(name)) {
        return "ERR BAD_NAME";
    }
    int ridx = 0;
    if (!parseIndex(args[1], &ridx)) {
        return "ERR SYNTAX";
    }
    Dataset *ds = findDs(state, name);
    if (ds == NULL) {
        return "ERR NO_DS";
    }
    int cidx = findCol(*ds, cname);
    if (cidx < 0) {
        return "ERR NO_COL";
    }
    if (ridx >= static_cast<int>(ds->rows.size())) {
        return "ERR NO_ROW";
    }
    std::string value;
    if (!coerceCell(raw, ds->cols[cidx].type, &value)) {
        return "ERR BAD_VALUE";
    }
    pushHistory(state);
    setCell(*ds, ridx, cidx, value);
    return "OK SET " + name + " " + std::to_string(ridx) + " " + cname;
}

std::string cmdDelrow(Store &state, const std::vector<std::string> &args) {
    if (args.size() != 2) {
        return "ERR SYNTAX";
    }
    const std::string &name = args[0];
    if (!validName(name)) {
        return "ERR BAD_NAME";
    }
    int ridx = 0;
    if (!parseIndex(args[1], &ridx)) {
        return "ERR SYNTAX";
    }
    Dataset *ds = findDs(state, name);
    if (ds == NULL) {
        return "ERR NO_DS";
    }
    if (ridx >= static_cast<int>(ds->rows.size())) {
        return "ERR NO_ROW";
    }
    pushHistory(state);
    int left = deleteRow(*ds, ridx);
    return "OK DELROW " + name + " " + std::to_string(ridx) + " " + std::to_string(left);
}
