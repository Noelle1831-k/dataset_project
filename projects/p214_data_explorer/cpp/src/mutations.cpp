#include "app.hpp"

void handleCreate(Store &store, History &hist, const std::vector<std::string> &args) {
    if (args.size() != 2) {
        fail(ERR_SYNTAX);
        return;
    }
    const std::string &name = args[0];
    if (!validName(name)) {
        fail(ERR_BAD_NAME);
        return;
    }
    std::vector<std::string> cols;
    std::string errCode;
    if (!parseCols(args[1], cols, errCode)) {
        fail(errCode);
        return;
    }
    if (store.find(name) != nullptr) {
        fail(ERR_TABLE_EXISTS);
        return;
    }
    if (store.tableCount() >= MAX_TABLES) {
        fail(ERR_TABLE_LIMIT);
        return;
    }
    hist.record(store, "CREATE " + name);
    Table table;
    table.name = name;
    table.cols = cols;
    store.addTable(table);
    std::printf("OK CREATED %s %d\n", name.c_str(), static_cast<int>(cols.size()));
}

void handleInsert(Store &store, History &hist, const std::vector<std::string> &args) {
    if (args.size() != 3) {
        fail(ERR_SYNTAX);
        return;
    }
    Table *table = store.find(args[0]);
    if (table == nullptr) {
        fail(ERR_NO_TABLE);
        return;
    }
    long long rid = 0;
    if (!parseInteger(args[1], rid) || rid < 0) {
        fail(ERR_BAD_INT);
        return;
    }
    std::vector<std::string> cells;
    std::string current;
    const std::string &packed = args[2];
    for (std::size_t i = 0; i < packed.size(); ++i) {
        if (packed[i] == ',') {
            cells.push_back(current);
            current.clear();
        } else {
            current.push_back(packed[i]);
        }
    }
    cells.push_back(current);
    if (cells.size() != table->cols.size()) {
        fail(ERR_ARITY);
        return;
    }
    std::vector<long long> values;
    for (std::size_t i = 0; i < cells.size(); ++i) {
        long long value = 0;
        if (!parseInteger(cells[i], value)) {
            fail(ERR_BAD_INT);
            return;
        }
        values.push_back(value);
    }
    if (table->findRow(rid) != nullptr) {
        fail(ERR_ROW_EXISTS);
        return;
    }
    hist.record(store, "INSERT " + table->name);
    table->insertRow(rid, values);
    std::printf("OK INSERTED %s %lld\n", table->name.c_str(), rid);
}

void handleUpdate(Store &store, History &hist, const std::vector<std::string> &args) {
    if (args.size() != 4) {
        fail(ERR_SYNTAX);
        return;
    }
    Table *table = store.find(args[0]);
    if (table == nullptr) {
        fail(ERR_NO_TABLE);
        return;
    }
    long long rid = 0;
    if (!parseInteger(args[1], rid) || rid < 0) {
        fail(ERR_BAD_INT);
        return;
    }
    Row *row = table->findRow(rid);
    if (row == nullptr) {
        fail(ERR_NO_ROW);
        return;
    }
    int idx = table->colIndex(args[2]);
    if (idx < 0) {
        fail(ERR_NO_COL);
        return;
    }
    long long value = 0;
    if (!parseInteger(args[3], value)) {
        fail(ERR_BAD_INT);
        return;
    }
    hist.record(store, "UPDATE " + table->name);
    row->vals[static_cast<std::size_t>(idx)] = value;
    std::printf("OK UPDATED %s %lld\n", table->name.c_str(), rid);
}

void handleDelete(Store &store, History &hist, const std::vector<std::string> &args) {
    if (args.size() != 2) {
        fail(ERR_SYNTAX);
        return;
    }
    Table *table = store.find(args[0]);
    if (table == nullptr) {
        fail(ERR_NO_TABLE);
        return;
    }
    long long rid = 0;
    if (!parseInteger(args[1], rid) || rid < 0) {
        fail(ERR_BAD_INT);
        return;
    }
    if (table->findRow(rid) == nullptr) {
        fail(ERR_NO_ROW);
        return;
    }
    std::string tableName = table->name;
    hist.record(store, "DELETE " + tableName);
    table->removeRow(rid);
    std::printf("OK DELETED %s %lld\n", tableName.c_str(), rid);
}
