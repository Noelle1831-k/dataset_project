#include "app.hpp"

static std::string pair_text(const std::vector<Coord> &cells) {
    std::string out;
    for (std::size_t i = 0; i < cells.size(); i += 1) {
        out += " " + std::to_string(cells[i].r) + "," +
               std::to_string(cells[i].c);
    }
    return out;
}

std::vector<std::string> handle_query(Store &store,
                                      const std::vector<std::string> &tokens) {
    std::vector<std::string> out;
    if (tokens.size() < 2) {
        out.push_back("ERR ARGS");
        return out;
    }
    std::string sub = tokens[1];
    if (sub == "BOARD") {
        if (tokens.size() != 2) {
            out.push_back("ERR ARGS");
            return out;
        }
        out.push_back("BOARD " + std::to_string(store.rows) + " " +
                      std::to_string(store.cols));
        for (int r = 1; r <= store.rows; r += 1) {
            std::string row;
            for (int c = 1; c <= store.cols; c += 1) {
                int value = store.get(r, c);
                if (value == 0) {
                    row += ".";
                } else {
                    row += std::to_string(value);
                }
            }
            out.push_back(row);
        }
        return out;
    }
    if (sub == "CELL") {
        if (tokens.size() != 4) {
            out.push_back("ERR ARGS");
            return out;
        }
        long long r = 0;
        long long c = 0;
        if (!parse_int(tokens[2], r) || !parse_int(tokens[3], c)) {
            out.push_back("ERR ARGS");
            return out;
        }
        if (!cell_ok(store.rows, store.cols, r, c)) {
            out.push_back("ERR RANGE");
            return out;
        }
        int value = store.get(static_cast<int>(r), static_cast<int>(c));
        std::string mark = value == 0 ? "." : std::to_string(value);
        out.push_back("CELL " + std::to_string(r) + " " + std::to_string(c) +
                      " " + mark);
        return out;
    }
    if (sub == "COLOR" || sub == "ANCHORS") {
        if (tokens.size() != 3) {
            out.push_back("ERR ARGS");
            return out;
        }
        long long color = 0;
        if (!parse_int(tokens[2], color)) {
            out.push_back("ERR ARGS");
            return out;
        }
        if (!color_ok(color)) {
            out.push_back("ERR COLOR");
            return out;
        }
        int hue = static_cast<int>(color);
        if (sub == "COLOR") {
            std::vector<Coord> cells = store.color_cells(hue);
            out.push_back("COLOR " + std::to_string(hue) + " " +
                          std::to_string(static_cast<int>(cells.size())) +
                          pair_text(cells));
            return out;
        }
        std::vector<Coord> cells = store.anchors_of(hue);
        out.push_back("ANCHORS " + std::to_string(hue) + " " +
                      std::to_string(static_cast<int>(cells.size())) +
                      pair_text(cells));
        return out;
    }
    out.push_back("ERR ARGS");
    return out;
}
