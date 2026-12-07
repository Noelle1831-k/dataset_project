#include "app.hpp"

#include <iostream>
#include <string>
#include <vector>

static void fail(const std::string &code) {
    std::cout << "ERR " << code << "\n";
}

static bool run_command(Store &store, const std::string &text) {
    std::vector<std::string> tokens = split_ws(text);
    if (tokens.empty()) {
        return true;
    }
    const std::string &command = tokens[0];
    if (command == "QUIT") {
        if (tokens.size() == 1) {
            return false;
        }
        fail("ARGS");
        return true;
    }
    if (command == "INIT") {
        if (tokens.size() < 2) {
            fail("ARGS");
            return true;
        }
        if (!valid_id(tokens[1])) {
            fail("BAD_ID");
            return true;
        }
        if (tokens.size() < 4) {
            fail("ARGS");
            return true;
        }
        int rows = parse_int(tokens[2], 1, 50);
        int cols = parse_int(tokens[3], 1, 50);
        if (rows < 1 || cols < 1 || rows * cols > 2500 ||
            tokens.size() != static_cast<std::size_t>(4 + rows)) {
            fail("ARGS");
            return true;
        }
        std::vector<std::string> cells;
        const std::string allowed = "._#PE*T";
        for (int y = 0; y < rows; y += 1) {
            const std::string &row = tokens[4 + y];
            if (static_cast<int>(row.size()) != cols) {
                fail("ARGS");
                return true;
            }
            for (char ch : row) {
                if (allowed.find(ch) == std::string::npos) {
                    fail("ARGS");
                    return true;
                }
            }
            cells.push_back(row);
        }
        if (store_find(store, tokens[1]) != nullptr) {
            fail("EXISTS");
            return true;
        }
        int added = store_add(store, tokens[1], rows, cols, cells);
        if (added == 1) {
            fail("BAD_LEVEL");
        } else if (added == 2) {
            fail("LIMIT");
        } else {
            std::cout << "OK INIT " << tokens[1] << "\n";
        }
        return true;
    }
    if (command == "MOVE") {
        if (tokens.size() != 4) {
            fail("ARGS");
            return true;
        }
        Level *level = store_find(store, tokens[1]);
        char direction = parse_dir(tokens[2]);
        int steps = parse_int(tokens[3], 1, 99);
        if (level == nullptr) {
            fail("NO_LEVEL");
        } else if (direction == '\0') {
            fail("BAD_DIR");
        } else if (steps < 0) {
            fail("RANGE");
        } else if (level->status == "SOLVED") {
            fail("SOLVED");
        } else {
            apply_move(*level, direction, steps);
            std::cout << "OK MOVE " << level->id << " " << level->px << " "
                      << level->py << " " << level->moves << " "
                      << level->score << " " << level->status << "\n";
        }
        return true;
    }
    if (command == "UNDO") {
        if (tokens.size() != 2) {
            fail("ARGS");
            return true;
        }
        Level *level = store_find(store, tokens[1]);
        if (level == nullptr) {
            fail("NO_LEVEL");
        } else if (!undo_level(*level)) {
            fail("NO_HISTORY");
        } else {
            std::cout << "OK UNDO " << level->id << "\n";
        }
        return true;
    }
    if (command == "STATE") {
        if (tokens.size() != 2) {
            fail("ARGS");
            return true;
        }
        Level *level = store_find(store, tokens[1]);
        if (level == nullptr) {
            fail("NO_LEVEL");
        } else {
            std::cout << state_line(*level) << "\n";
        }
        return true;
    }
    if (command == "RANK") {
        if (tokens.size() != 2) {
            fail("ARGS");
            return true;
        }
        int top_k = parse_int(tokens[1], 1, 100);
        if (top_k < 0) {
            fail("RANGE");
            return true;
        }
        for (const std::string &row : rank_lines(store, top_k)) {
            std::cout << row << "\n";
        }
        return true;
    }
    if (command == "STATS") {
        if (tokens.size() != 1) {
            fail("ARGS");
        } else {
            std::cout << stats_line(store) << "\n";
        }
        return true;
    }
    if (command == "DELETE") {
        if (tokens.size() != 2) {
            fail("ARGS");
            return true;
        }
        if (!store_delete(store, tokens[1])) {
            fail("NO_LEVEL");
        } else {
            std::cout << "OK DELETE " << tokens[1] << "\n";
        }
        return true;
    }
    fail("UNKNOWN");
    return true;
}

int main(void) {
    Store store;
    std::string line;
    while (std::getline(std::cin, line)) {
        if (!run_command(store, line)) {
            break;
        }
    }
    return 0;
}
