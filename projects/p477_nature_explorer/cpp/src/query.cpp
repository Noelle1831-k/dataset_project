#include "app.hpp"

#include <iostream>

using namespace std;

void cmd_list(const Store &store, const vector<string> &args) {
    if (args.size() < 2 || args.size() > 3) {
        cout << "ERR ARG\n";
        return;
    }
    const string &kind_filter = args[0];
    const string &habitat_filter = args[1];
    if (kind_filter != "ALL" && !is_kind(kind_filter)) {
        cout << "ERR DOMAIN\n";
        return;
    }
    if (habitat_filter != "ALL" && !is_habitat(habitat_filter)) {
        cout << "ERR DOMAIN\n";
        return;
    }
    long long threshold = 0;
    if (args.size() == 3) {
        if (!parse_integer(args[2], threshold)) {
            cout << "ERR ARG\n";
            return;
        }
        if (threshold < 0 || threshold > 100) {
            cout << "ERR DOMAIN\n";
            return;
        }
    }
    int emitted = 0;
    for (size_t i = 0; i < store.items.size(); i += 1) {
        const Entity &entity = store.items[i];
        if (kind_filter != "ALL" && entity.kind != kind_filter) {
            continue;
        }
        if (habitat_filter != "ALL" && entity.habitat != habitat_filter) {
            continue;
        }
        if (entity.rarity < threshold) {
            continue;
        }
        cout << entity.id << '|' << entity.kind << '|' << entity.habitat
             << '|' << entity.rarity << '|' << entity.count << '|'
             << entity.name << '\n';
        emitted += 1;
    }
    cout << "END " << emitted << '\n';
}
