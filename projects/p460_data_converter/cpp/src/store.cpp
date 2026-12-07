#include "app.hpp"

Store makeStore() {
    Store state;
    return state;
}

Dataset *findDs(Store &state, const std::string &name) {
    std::map<std::string, Dataset>::iterator it = state.datasets.find(name);
    if (it == state.datasets.end()) {
        return NULL;
    }
    return &it->second;
}

int countDs(const Store &state) {
    return static_cast<int>(state.datasets.size());
}

Dataset *createDs(Store &state, const std::string &name, const std::string &fmt) {
    Dataset ds;
    ds.name = name;
    ds.fmt = fmt;
    state.datasets[name] = ds;
    return &state.datasets[name];
}

int findCol(const Dataset &ds, const std::string &cname) {
    for (std::size_t idx = 0; idx < ds.cols.size(); idx += 1) {
        if (ds.cols[idx].name == cname) {
            return static_cast<int>(idx);
        }
    }
    return -1;
}

void addCol(Dataset &ds, const std::string &cname, const std::string &ctype) {
    Column col;
    col.name = cname;
    col.type = ctype;
    ds.cols.push_back(col);
}

int addRow(Dataset &ds, const std::vector<std::string> &cells) {
    Row row;
    row.cells = cells;
    ds.rows.push_back(row);
    return static_cast<int>(ds.rows.size()) - 1;
}

const std::string &getCell(const Dataset &ds, int ridx, int cidx) {
    return ds.rows[ridx].cells[cidx];
}

void setCell(Dataset &ds, int ridx, int cidx, const std::string &value) {
    ds.rows[ridx].cells[cidx] = value;
}

int deleteRow(Dataset &ds, int ridx) {
    ds.rows.erase(ds.rows.begin() + ridx);
    return static_cast<int>(ds.rows.size());
}

Dataset cloneDs(const Dataset &ds) {
    Dataset copy;
    copy.name = ds.name;
    copy.fmt = ds.fmt;
    copy.cols = ds.cols;
    copy.rows = ds.rows;
    return copy;
}
