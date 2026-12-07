#include "app.hpp"

void print_error(const std::string &code) {
    std::cout << code << "\n";
}

void do_init(Store &store, History &hist, const std::vector<std::string> &parts) {
    int rows = 0;
    int cols = 0;
    int target = 0;
    if (!parse_init(parts, rows, cols, target)) {
        print_error("ERR BAD_ARGS");
        return;
    }
    if (rows < 1 || rows > 20 || cols < 1 || cols > 20) {
        print_error("ERR RANGE");
        return;
    }
    if (target < 1 || target > rows * cols) {
        print_error("ERR RANGE");
        return;
    }
    store.reset(rows, cols, target);
    hist.clear();
    std::cout << "OK INIT " << rows << " " << cols << " " << target << "\n";
}

void do_set(Store &store, History &hist, const std::vector<std::string> &parts) {
    int r = 0;
    int c = 0;
    int value = 0;
    if (!parse_set(parts, r, c, value)) {
        print_error("ERR BAD_ARGS");
        return;
    }
    std::string error = apply_set(store, hist, r, c, value);
    if (!error.empty()) {
        print_error(error);
        return;
    }
    std::cout << "OK SET " << r << " " << c << " " << value << "\n";
}

void do_step(Store &store, History &hist, const std::vector<std::string> &parts) {
    int r = 0;
    int c = 0;
    if (!parse_step(parts, r, c)) {
        print_error("ERR BAD_ARGS");
        return;
    }
    std::string error = apply_step(store, hist, r, c);
    if (!error.empty()) {
        print_error(error);
        return;
    }
    int complete = analytics_complete(store) ? 1 : 0;
    std::cout << "OK STEP " << store.path.size() << " "
              << analytics_score(store) << " " << complete << "\n";
}

void do_undo(Store &store, History &hist, const std::vector<std::string> &parts) {
    if (parts.size() != 1) {
        print_error("ERR BAD_ARGS");
        return;
    }
    std::string result = undo_last(store, hist);
    if (result.rfind("ERR", 0) == 0) {
        print_error(result);
        return;
    }
    std::cout << "OK UNDO " << result << "\n";
}

void do_query(Store &store, const std::vector<std::string> &parts) {
    int r1 = 0;
    int c1 = 0;
    int r2 = 0;
    int c2 = 0;
    if (!parse_query(parts, r1, c1, r2, c2)) {
        print_error("ERR BAD_ARGS");
        return;
    }
    if (!store.initialized) {
        print_error("ERR NO_INIT");
        return;
    }
    int count = 0;
    int total = 0;
    int smallest = 0;
    int largest = 0;
    if (!query_range_stats(store, r1, c1, r2, c2, count, total, smallest, largest)) {
        print_error("ERR RANGE");
        return;
    }
    std::cout << "QUERY " << count << " " << total << " "
              << smallest << " " << largest << "\n";
}

void do_top(Store &store, const std::vector<std::string> &parts) {
    int limit = 0;
    if (!parse_top(parts, limit)) {
        print_error("ERR BAD_ARGS");
        return;
    }
    if (!store.initialized) {
        print_error("ERR NO_INIT");
        return;
    }
    if (limit <= 0) {
        print_error("ERR BAD_ARGS");
        return;
    }
    std::vector<Candidate> result = rank_candidates(store, limit);
    std::cout << "TOP " << result.size() << "\n";
    for (std::size_t index = 0; index < result.size(); index += 1) {
        Candidate item = result[index];
        std::cout << "CAND " << item.rank << " " << item.r << " " << item.c
                  << " " << item.value << " " << item.mobility << "\n";
    }
}

void do_stats(Store &store, History &hist, const std::vector<std::string> &parts) {
    if (parts.size() != 1) {
        print_error("ERR BAD_ARGS");
        return;
    }
    if (!store.initialized) {
        print_error("ERR NO_INIT");
        return;
    }
    std::vector<int> values = analytics_stats(store, hist);
    std::cout << "STATS";
    for (std::size_t index = 0; index < values.size(); index += 1) {
        std::cout << " " << values[index];
    }
    std::cout << "\n";
}

int main() {
    Store store;
    History hist;
    std::string line;
    while (std::getline(std::cin, line)) {
        std::vector<std::string> parts = tokenize(line);
        if (parts.empty()) {
            continue;
        }
        std::string command = parts[0];
        if (command == "QUIT") {
            break;
        }
        if (command == "INIT") {
            do_init(store, hist, parts);
        } else if (command == "SET") {
            do_set(store, hist, parts);
        } else if (command == "STEP") {
            do_step(store, hist, parts);
        } else if (command == "UNDO") {
            do_undo(store, hist, parts);
        } else if (command == "QUERY") {
            do_query(store, parts);
        } else if (command == "TOP") {
            do_top(store, parts);
        } else if (command == "STATS") {
            do_stats(store, hist, parts);
        } else {
            print_error("ERR UNKNOWN");
        }
    }
    return 0;
}
