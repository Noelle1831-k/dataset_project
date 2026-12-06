#include "app.hpp"

int Table::colIndex(const std::string &col) const {
    for (std::size_t i = 0; i < cols.size(); ++i) {
        if (cols[i] == col) {
            return static_cast<int>(i);
        }
    }
    return -1;
}

const Row *Table::findRow(long long id) const {
    long long low = 0;
    long long high = static_cast<long long>(rows.size()) - 1;
    while (low <= high) {
        long long mid = low + (high - low) / 2;
        if (rows[static_cast<std::size_t>(mid)].id == id) {
            return &rows[static_cast<std::size_t>(mid)];
        }
        if (rows[static_cast<std::size_t>(mid)].id < id) {
            low = mid + 1;
        } else {
            high = mid - 1;
        }
    }
    return nullptr;
}

Row *Table::findRow(long long id) {
    long long low = 0;
    long long high = static_cast<long long>(rows.size()) - 1;
    while (low <= high) {
        long long mid = low + (high - low) / 2;
        if (rows[static_cast<std::size_t>(mid)].id == id) {
            return &rows[static_cast<std::size_t>(mid)];
        }
        if (rows[static_cast<std::size_t>(mid)].id < id) {
            low = mid + 1;
        } else {
            high = mid - 1;
        }
    }
    return nullptr;
}

void Table::insertRow(long long id, const std::vector<long long> &vals) {
    Row row;
    row.id = id;
    row.vals = vals;
    std::size_t pos = 0;
    while (pos < rows.size() && rows[pos].id < id) {
        pos += 1;
    }
    rows.insert(rows.begin() + static_cast<long long>(pos), row);
}

bool Table::removeRow(long long id) {
    for (std::size_t i = 0; i < rows.size(); ++i) {
        if (rows[i].id == id) {
            rows.erase(rows.begin() + static_cast<long long>(i));
            return true;
        }
    }
    return false;
}

long long Table::rowCount() const {
    return static_cast<long long>(rows.size());
}

Table *Store::find(const std::string &name) {
    for (std::size_t i = 0; i < tables.size(); ++i) {
        if (tables[i].name == name) {
            return &tables[i];
        }
    }
    return nullptr;
}

const Table *Store::find(const std::string &name) const {
    for (std::size_t i = 0; i < tables.size(); ++i) {
        if (tables[i].name == name) {
            return &tables[i];
        }
    }
    return nullptr;
}

void Store::addTable(const Table &table) {
    tables.push_back(table);
}

long long Store::tableCount() const {
    return static_cast<long long>(tables.size());
}

std::vector<std::string> Store::tableNames() const {
    std::vector<std::string> names;
    for (std::size_t i = 0; i < tables.size(); ++i) {
        names.push_back(tables[i].name);
    }
    std::sort(names.begin(), names.end());
    return names;
}

Store Store::clone() const {
    Store copy = *this;
    return copy;
}
