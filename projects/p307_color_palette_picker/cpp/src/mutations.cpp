#include "app.hpp"

std::vector<std::string> add_photo(Store &store, History &history, const std::string &pid,
                                   const std::vector<Color> &colors)
{
    std::vector<std::string> lines;
    if (store.has(pid)) {
        lines.push_back("ERR DUP");
        return lines;
    }
    history.record(store);
    Photo photo;
    photo.pid = pid;
    photo.colors = colors;
    photo.has_palette = false;
    store.insert(photo);
    lines.push_back("OK PHOTO " + pid + " " + std::to_string(static_cast<int>(colors.size())));
    return lines;
}

std::vector<std::string> drop_photo(Store &store, History &history, const std::string &pid)
{
    std::vector<std::string> lines;
    if (!store.has(pid)) {
        lines.push_back("ERR MISSING");
        return lines;
    }
    history.record(store);
    store.remove(pid);
    lines.push_back("OK DROP " + pid);
    return lines;
}

std::vector<std::string> extract_palette(Store &store, History &history, const std::string &pid, int limit)
{
    std::vector<std::string> lines;
    Photo *record = store.get(pid);
    if (record == NULL) {
        lines.push_back("ERR MISSING");
        return lines;
    }
    if (limit > static_cast<int>(record->colors.size())) {
        lines.push_back("ERR RANGE");
        return lines;
    }
    history.record(store);
    record->palette = build_palette(record->colors, limit);
    record->has_palette = true;
    lines.push_back("OK EXTRACT " + pid + " " + std::to_string(static_cast<int>(record->palette.size())));
    return lines;
}

std::vector<std::string> render_palette(const Photo &photo)
{
    std::vector<std::string> lines;
    lines.push_back("PALETTE " + photo.pid + " " + std::to_string(static_cast<int>(photo.palette.size())));
    for (std::size_t i = 0; i < photo.palette.size(); i += 1) {
        const PaletteEntry &entry = photo.palette[i];
        Color color;
        color.r = entry.r;
        color.g = entry.g;
        color.b = entry.b;
        lines.push_back(format_hex(color) + " " + std::to_string(entry.count));
    }
    return lines;
}
