#include "app.hpp"

#include <string>

using namespace std;

vector<string> query_board(const AppState &state) {
    vector<string> lines;
    lines.push_back("BOARD " + to_string(state.width) + " " + to_string(state.height));
    for (int y = 0; y < state.height; ++y) {
        string row;
        for (int x = 0; x < state.width; ++x) {
            row.push_back(board_get(state, x, y) ? '#' : '.');
        }
        lines.push_back(row);
    }
    return lines;
}

vector<string> query_piece(const AppState &state, const string &id) {
    for (size_t i = 0; i < state.pieces.size(); ++i) {
        const Piece &piece = state.pieces[i];
        if (piece.id != id) {
            continue;
        }
        string head = "PIECE " + piece.id + " " + piece.shape + " " +
                      to_string(piece.size);
        if (!piece.placed) {
            return vector<string>{head + " UNPLACED"};
        }
        head += " " + to_string(piece.x) + " " + to_string(piece.y) + " " +
                to_string(piece.rot) + " " + to_string(cell_count(piece));
        return vector<string>{head};
    }
    return vector<string>{"ERR NOT_FOUND"};
}

vector<string> query_free(const AppState &state) {
    int width = state.width;
    int height = state.height;
    vector<unsigned char> seen(static_cast<size_t>(width * height), 0);
    int free_cells = 0;
    int components = 0;
    int largest = 0;
    for (int sy = 0; sy < height; ++sy) {
        for (int sx = 0; sx < width; ++sx) {
            if (board_get(state, sx, sy) != 0) {
                continue;
            }
            free_cells += 1;
            int index = sy * width + sx;
            if (seen[static_cast<size_t>(index)] != 0) {
                continue;
            }
            components += 1;
            int size = 0;
            vector<pair<int, int> > queue;
            queue.push_back(make_pair(sx, sy));
            seen[static_cast<size_t>(index)] = 1;
            while (!queue.empty()) {
                pair<int, int> cell = queue.back();
                queue.pop_back();
                size += 1;
                int x = cell.first;
                int y = cell.second;
                int nx = x + 1;
                int ny = y;
                for (int direction = 0; direction < 4; ++direction) {
                    if (direction == 1) {
                        nx = x - 1;
                        ny = y;
                    } else if (direction == 2) {
                        nx = x;
                        ny = y + 1;
                    } else if (direction == 3) {
                        nx = x;
                        ny = y - 1;
                    }
                    if (nx < 0 || ny < 0 || nx >= width || ny >= height) {
                        continue;
                    }
                    int nindex = ny * width + nx;
                    if (seen[static_cast<size_t>(nindex)] != 0) {
                        continue;
                    }
                    if (board_get(state, nx, ny) != 0) {
                        continue;
                    }
                    seen[static_cast<size_t>(nindex)] = 1;
                    queue.push_back(make_pair(nx, ny));
                }
            }
            if (size > largest) {
                largest = size;
            }
        }
    }
    return vector<string>{"FREE " + to_string(free_cells) + " " +
                          to_string(components) + " " + to_string(largest)};
}

vector<string> query_top(const AppState &state, int limit) {
    vector<Piece> placed = top_placed(state);
    int shown = limit;
    if (shown > static_cast<int>(placed.size())) {
        shown = static_cast<int>(placed.size());
    }
    vector<string> lines;
    lines.push_back("TOP " + to_string(shown));
    for (int i = 0; i < shown; ++i) {
        lines.push_back(placed[static_cast<size_t>(i)].id + " " +
                        to_string(cell_count(placed[static_cast<size_t>(i)])));
    }
    return lines;
}

vector<string> query_hint(const AppState &state) {
    Hint hint = find_hint(state);
    if (!hint.found) {
        return vector<string>{"HINT NONE"};
    }
    return vector<string>{"HINT " + hint.piece.id + " " + to_string(hint.x) + " " +
                          to_string(hint.y) + " " + to_string(hint.rot) + " " +
                          to_string(hint.count)};
}
