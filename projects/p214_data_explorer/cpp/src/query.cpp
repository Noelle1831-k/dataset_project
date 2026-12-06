#include "app.hpp"

bool matchOp(long long value, const std::string &op, long long target) {
    if (op == "eq") {
        return value == target;
    }
    if (op == "ne") {
        return value != target;
    }
    if (op == "lt") {
        return value < target;
    }
    if (op == "le") {
        return value <= target;
    }
    if (op == "gt") {
        return value > target;
    }
    if (op == "ge") {
        return value >= target;
    }
    return false;
}

void printRow(const Row &row) {
    std::printf("ROW %lld", row.id);
    for (std::size_t i = 0; i < row.vals.size(); ++i) {
        std::printf(" %lld", row.vals[i]);
    }
    std::printf("\n");
}

std::vector<long long> filterIds(const Table &table, int idx, const std::string &op, long long target) {
    std::vector<long long> matched;
    for (std::size_t i = 0; i < table.rows.size(); ++i) {
        long long value = table.rows[i].vals[static_cast<std::size_t>(idx)];
        if (matchOp(value, op, target)) {
            matched.push_back(table.rows[i].id);
        }
    }
    return matched;
}

void handleFilter(Store &store, History &, const std::vector<std::string> &args) {
    if (args.size() != 4) {
        fail(ERR_SYNTAX);
        return;
    }
    const Table *table = store.find(args[0]);
    if (table == nullptr) {
        fail(ERR_NO_TABLE);
        return;
    }
    int idx = table->colIndex(args[1]);
    if (idx < 0) {
        fail(ERR_NO_COL);
        return;
    }
    const std::string &op = args[2];
    if (op != "eq" && op != "ne" && op != "lt" && op != "le" && op != "gt" && op != "ge") {
        fail(ERR_BAD_OP);
        return;
    }
    long long target = 0;
    if (!parseInteger(args[3], target)) {
        fail(ERR_BAD_INT);
        return;
    }
    std::vector<long long> ids = filterIds(*table, idx, op, target);
    long long count = 0;
    for (std::size_t i = 0; i < ids.size(); ++i) {
        const Row *row = table->findRow(ids[i]);
        if (row != nullptr) {
            printRow(*row);
            count += 1;
        }
    }
    std::printf("END %lld\n", count);
}

void handleSort(Store &store, History &, const std::vector<std::string> &args) {
    if (args.size() != 4) {
        fail(ERR_SYNTAX);
        return;
    }
    const Table *table = store.find(args[0]);
    if (table == nullptr) {
        fail(ERR_NO_TABLE);
        return;
    }
    int idx = table->colIndex(args[1]);
    if (idx < 0) {
        fail(ERR_NO_COL);
        return;
    }
    const std::string &mode = args[2];
    if (mode != "asc" && mode != "desc") {
        fail(ERR_BAD_ARG);
        return;
    }
    long long limit = 0;
    if (!parseInteger(args[3], limit) || limit < 0) {
        fail(ERR_BAD_ARG);
        return;
    }
    std::vector<long long> ids = rankedIds(*table, idx, mode == "desc");
    long long count = 0;
    for (std::size_t i = 0; i < ids.size(); ++i) {
        if (count >= limit) {
            break;
        }
        const Row *row = table->findRow(ids[i]);
        if (row != nullptr) {
            printRow(*row);
            count += 1;
        }
    }
    std::printf("END %lld\n", count);
}

void handleTables(Store &store, History &, const std::vector<std::string> &args) {
    if (!args.empty()) {
        fail(ERR_SYNTAX);
        return;
    }
    std::vector<std::string> names = store.tableNames();
    for (std::size_t i = 0; i < names.size(); ++i) {
        const Table *table = store.find(names[i]);
        if (table != nullptr) {
            std::printf("TABLE %s %lld %d\n", table->name.c_str(), table->rowCount(),
                        static_cast<int>(table->cols.size()));
        }
    }
    std::printf("END %d\n", static_cast<int>(names.size()));
}
