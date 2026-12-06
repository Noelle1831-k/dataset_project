#include "app.hpp"

namespace app {

std::string dispatch(Store &store, const std::vector<std::string> &toks) {
    std::string verb = toks[0];
    std::vector<std::string> args(toks.begin() + 1, toks.end());
    if (verb == "STUDY") {
        return cmd_study(store, args);
    }
    if (verb == "LESION") {
        return cmd_lesion(store, args);
    }
    if (verb == "MEASURE") {
        return cmd_measure(store, args);
    }
    if (verb == "UPDATE") {
        return cmd_update(store, args);
    }
    if (verb == "DELETE") {
        return cmd_delete(store, args);
    }
    if (verb == "UNDO") {
        return cmd_undo(store, args);
    }
    if (verb == "QUERY") {
        return cmd_query(store, args);
    }
    if (verb == "RANK") {
        return cmd_rank(store, args);
    }
    if (verb == "STATS") {
        if (!args.empty()) {
            return "ERR ARG";
        }
        return cmd_stats(store);
    }
    if (verb == "REPORT") {
        return cmd_report(store, args);
    }
    if (verb == "RESET") {
        if (!args.empty()) {
            return "ERR ARG";
        }
        store.reset();
        return "RESET";
    }
    return "ERR SYNTAX";
}

std::string run_batch(Store &store, int k, std::istream &in) {
    std::vector<std::string> outs;
    int mark_value = undo_depth(store);
    bool failed = false;
    int applied = 0;
    while (applied < k) {
        std::string line;
        if (!std::getline(in, line)) {
            outs.push_back("ERR ARG");
            failed = true;
            break;
        }
        std::vector<std::string> toks = tokenize(line);
        if (toks.empty()) {
            continue;
        }
        applied += 1;
        std::string result = dispatch(store, toks);
        outs.push_back(result);
        if (result.rfind("ERR", 0) == 0) {
            failed = true;
        }
    }
    if (failed) {
        rollback_to(store, mark_value);
        outs.push_back("BATCH ROLLBACK");
    }
    std::string joined;
    for (std::size_t i = 0; i < outs.size(); i++) {
        if (i > 0) {
            joined += "\n";
        }
        joined += outs[i];
    }
    return joined;
}

int run_loop(std::istream &in) {
    Store store;
    std::string line;
    while (std::getline(in, line)) {
        std::vector<std::string> toks = tokenize(line);
        if (toks.empty()) {
            continue;
        }
        if (toks[0] == "QUIT") {
            break;
        }
        if (toks[0] == "BATCH") {
            if (toks.size() != 2) {
                std::cout << "ERR ARG\n";
                continue;
            }
            int k = 0;
            if (!parse_int(toks[1], k) || k < 1 || k > MAX_BATCH) {
                std::cout << "ERR OVERFLOW\n";
                continue;
            }
            std::string text = run_batch(store, k, in);
            if (!text.empty()) {
                std::cout << text << "\n";
            }
            continue;
        }
        std::cout << dispatch(store, toks) << "\n";
    }
    return 0;
}

}  // namespace app

int main(void) {
    return app::run_loop(std::cin);
}
