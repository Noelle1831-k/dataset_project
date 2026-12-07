#include "app.hpp"

std::string add_product(Store &store, History &history, const std::vector<std::string> &args) {
    if (args.size() != 4 && args.size() != 5) {
        return "ERR ARGS";
    }
    const std::string &pid = args[0];
    const std::string &name = args[1];
    std::string category = args.size() == 5 ? args[4] : "general";
    if (!valid_id(pid) || !valid_name(name) || !valid_category(category)) {
        return "ERR ARGS";
    }
    long long revenue = 0;
    long long cost = 0;
    if (!parse_money(args[2], 1, revenue) || !parse_money(args[3], 0, cost)) {
        return "ERR ARGS";
    }
    if (store.get(pid) != nullptr) {
        return "ERR DUP";
    }
    Product product;
    product.pid = pid;
    product.name = name;
    product.revenue = revenue;
    product.cost = cost;
    product.category = category;
    store.add(product);
    history.record("ADD", Snapshot(product));
    return "OK ADD " + pid + " " + std::to_string(product.margin());
}

std::string update_product(Store &store, History &history, const std::vector<std::string> &args) {
    if (args.size() != 3) {
        return "ERR ARGS";
    }
    const std::string &pid = args[0];
    if (!valid_id(pid)) {
        return "ERR ARGS";
    }
    long long revenue = 0;
    long long cost = 0;
    if (!parse_money(args[1], 1, revenue) || !parse_money(args[2], 0, cost)) {
        return "ERR ARGS";
    }
    Product *old = store.get(pid);
    if (old == nullptr) {
        return "ERR NOTFOUND";
    }
    history.record("UPDATE", Snapshot(*old));
    Product product;
    product.pid = pid;
    product.name = old->name;
    product.revenue = revenue;
    product.cost = cost;
    product.category = old->category;
    store.replace(Snapshot(product));
    return "OK UPDATE " + pid + " " + std::to_string(product.margin());
}

std::string delete_product(Store &store, History &history, const std::vector<std::string> &args) {
    if (args.size() != 1) {
        return "ERR ARGS";
    }
    const std::string &pid = args[0];
    if (!valid_id(pid)) {
        return "ERR ARGS";
    }
    Product removed;
    if (!store.remove(pid, removed)) {
        return "ERR NOTFOUND";
    }
    history.record("DELETE", Snapshot(removed));
    return "OK DELETE " + pid;
}
