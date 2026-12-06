#include "app.hpp"

struct Row {
    int count;
    int key;
    int r;
    int g;
    int b;
};

int bucket_key(const Color &color)
{
    int r = color.r >> 5;
    int g = color.g >> 5;
    int b = color.b >> 5;
    if (r > 7) {
        r = 7;
    }
    if (g > 7) {
        g = 7;
    }
    if (b > 7) {
        b = 7;
    }
    return r * 64 + g * 8 + b;
}

static bool row_less(const Row &left, const Row &right)
{
    if (left.count != right.count) {
        return left.count > right.count;
    }
    return left.key < right.key;
}

std::vector<PaletteEntry> build_palette(const std::vector<Color> &colors, int limit)
{
    std::vector<PaletteEntry> result;
    if (limit <= 0) {
        return result;
    }
    std::map<int, std::vector<int> > buckets;
    for (std::size_t i = 0; i < colors.size(); i += 1) {
        const Color &color = colors[i];
        int key = bucket_key(color);
        auto found = buckets.find(key);
        if (found == buckets.end()) {
            std::vector<int> cell(4, 0);
            cell[0] = 1;
            cell[1] = color.r;
            cell[2] = color.g;
            cell[3] = color.b;
            buckets[key] = cell;
            continue;
        }
        found->second[0] += 1;
        found->second[1] += color.r;
        found->second[2] += color.g;
        found->second[3] += color.b;
    }
    std::vector<Row> rows;
    for (auto it = buckets.begin(); it != buckets.end(); ++it) {
        int count = it->second[0];
        if (count <= 0) {
            continue;
        }
        Row row;
        row.count = count;
        row.key = it->first;
        row.r = trunc_div(it->second[1], count);
        row.g = trunc_div(it->second[2], count);
        row.b = trunc_div(it->second[3], count);
        rows.push_back(row);
    }
    std::sort(rows.begin(), rows.end(), row_less);
    for (std::size_t i = 0; i < rows.size(); i += 1) {
        if (static_cast<int>(i) >= limit) {
            break;
        }
        PaletteEntry entry;
        entry.r = rows[i].r;
        entry.g = rows[i].g;
        entry.b = rows[i].b;
        entry.count = rows[i].count;
        result.push_back(entry);
    }
    return result;
}
