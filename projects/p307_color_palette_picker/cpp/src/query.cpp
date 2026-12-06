#include "app.hpp"

std::vector<std::string> palette_query(Store &store, const std::string &pid)
{
    std::vector<std::string> lines;
    Photo *record = store.get(pid);
    if (record == NULL) {
        lines.push_back("ERR MISSING");
        return lines;
    }
    if (!record->has_palette) {
        lines.push_back("ERR NOPALETTE");
        return lines;
    }
    return render_palette(*record);
}

int distance_sq(const Color &a, const Color &b)
{
    int dr = a.r - b.r;
    int dg = a.g - b.g;
    int db = a.b - b.b;
    return dr * dr + dg * dg + db * db;
}

std::vector<std::string> match_query(Store &store, const std::string &pid, const Color &target)
{
    std::vector<std::string> lines;
    Photo *record = store.get(pid);
    if (record == NULL) {
        lines.push_back("ERR MISSING");
        return lines;
    }
    if (!record->has_palette || record->palette.empty()) {
        lines.push_back("ERR NOPALETTE");
        return lines;
    }
    Color best;
    best.r = record->palette[0].r;
    best.g = record->palette[0].g;
    best.b = record->palette[0].b;
    int best_dist = distance_sq(best, target);
    for (std::size_t i = 1; i < record->palette.size(); i += 1) {
        Color candidate;
        candidate.r = record->palette[i].r;
        candidate.g = record->palette[i].g;
        candidate.b = record->palette[i].b;
        int dist = distance_sq(candidate, target);
        if (dist < best_dist) {
            best = candidate;
            best_dist = dist;
            continue;
        }
        if (dist == best_dist && format_hex(candidate) < format_hex(best)) {
            best = candidate;
            best_dist = dist;
        }
    }
    lines.push_back("MATCH " + format_hex(best) + " " + std::to_string(best_dist));
    return lines;
}
