#include "common.hpp"
using namespace std;
using namespace engine;

const char *engine::status_text(Status status) {
    switch (status) {
        case Status::Solved: return "solved";
        case Status::Conflict: return "conflict";
        case Status::Empty: return "empty";
        case Status::Progress: return "progress";
        default: return "progress";
    }
}

vector<Cell> engine::build_cells(const string &difficulty) {
    static const map<string, vector<string>> layouts = {
        {"EASY", {"530070000", "600195000", "098000060", "800060003", "400803001",
                  "700020006", "060000280", "000419005", "000080079"}},
        {"MEDIUM", {"000260701", "680070090", "190004500", "820100040", "004602900",
                    "050003028", "009300074", "040050036", "703018000"}},
        {"HARD", {"000000907", "000420180", "000705026", "800904000", "040000000",
                  "000038000", "000600000", "000000000", "000000000"}},
    };
    vector<Cell> cells;
    cells.reserve(81);
    const vector<string> &rows = layouts.at(difficulty);
    for (int row = 1; row <= 9; ++row) {
        for (int col = 1; col <= 9; ++col) {
            int value = rows[static_cast<size_t>(row - 1)][static_cast<size_t>(col - 1)] - '0';
            cells.push_back(Cell{row, col, value, value != 0});
        }
    }
    return cells;
}
