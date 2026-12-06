#include "app.hpp"

#include <algorithm>
#include <sstream>

using namespace std;

int focus_score(const Image &image) {
    int total = 0;
    int width = image.w;
    int height = image.h;
    for (int y = 0; y < height; y += 1) {
        for (int x = 0; x < width; x += 1) {
            int index = y * width + x;
            if (x + 1 < width) {
                total += abs(image.pixels[index] - image.pixels[index + 1]);
            }
            if (y + 1 < height) {
                total += abs(image.pixels[index] - image.pixels[index + width]);
            }
        }
    }
    return total;
}

vector<RankRow> rank_rows(Store &store, int limit) {
    vector<RankRow> rows;
    for (const string &ident : store.ids()) {
        Image *image = store.get(ident);
        long long total = 0;
        for (int value : image->pixels) {
            total += value;
        }
        RankRow row;
        row.ident = ident;
        row.focus = focus_score(*image);
        row.total = total;
        rows.push_back(row);
    }
    sort(rows.begin(), rows.end(), [](const RankRow &a, const RankRow &b) {
        if (a.focus != b.focus) {
            return a.focus > b.focus;
        }
        return a.ident < b.ident;
    });
    if (static_cast<int>(rows.size()) > limit) {
        rows.resize(limit);
    }
    return rows;
}

string rank_images(Store &store, int limit) {
    if (limit < 1 || limit > 1000) {
        return "ERR K";
    }
    vector<RankRow> rows = rank_rows(store, limit);
    ostringstream out;
    int position = 1;
    for (const RankRow &row : rows) {
        out << "RANK " << position << " " << row.ident << " " << row.focus
            << " " << row.total << "\n";
        position += 1;
    }
    out << "END " << rows.size();
    return out.str();
}
