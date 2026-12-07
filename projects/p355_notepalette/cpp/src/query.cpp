#include "app.hpp"

static const int kPidMin = 1;
static const int kPidMax = 999999;

static std::string upper_copy(const std::string &text) {
    std::string out;
    for (size_t i = 0; i < text.size(); i += 1) {
        char c = text[i];
        if (c >= 'a' && c <= 'z') {
            c = static_cast<char>(c - 'a' + 'A');
        }
        out.push_back(c);
    }
    return out;
}

static std::vector<std::string> show_one(const Palette &pal) {
    std::vector<std::string> lines;
    Stats st = palette_stats(pal.colors);
    lines.push_back("P " + std::to_string(pal.id) + " " + pal.name + " " +
                    pal.cat + " " + std::to_string(st.n));
    for (size_t i = 0; i < pal.colors.size(); i += 1) {
        const Color &col = pal.colors[i];
        std::string note = col.note.empty() ? "-" : col.note;
        lines.push_back("C " + std::to_string(static_cast<int>(i)) + " " + col.hex +
                        " " + note + " " + std::to_string(lum_of(col)) + " " +
                        std::to_string(hue_of(col)));
    }
    return lines;
}

static std::vector<std::string> show_all(Store &store) {
    std::vector<std::string> lines;
    std::vector<int> ids = store.ids();
    if (ids.empty()) {
        lines.push_back("NONE");
        return lines;
    }
    for (size_t i = 0; i < ids.size(); i += 1) {
        Palette *pal = store.get(ids[i]);
        if (pal == nullptr) {
            continue;
        }
        Stats st = palette_stats(pal->colors);
        lines.push_back("L " + std::to_string(ids[i]) + " " + pal->cat + " " +
                        std::to_string(st.n) + " " + std::to_string(st.avg));
    }
    return lines;
}

std::vector<std::string> query_handle(Store &store, const std::vector<std::string> &toks) {
    std::vector<std::string> lines;
    if (!arity(static_cast<int>(toks.size()), 1, 1)) {
        lines.push_back("ERR ARGS");
        return lines;
    }
    std::string target = upper_copy(toks[1]);
    if (target == "ALL") {
        return show_all(store);
    }
    int pid = 0;
    if (!parse_uint(toks[1], kPidMin, kPidMax, pid)) {
        lines.push_back("ERR ARGS");
        return lines;
    }
    Palette *pal = store.get(pid);
    if (pal == nullptr) {
        lines.push_back("ERR NOENT");
        return lines;
    }
    return show_one(*pal);
}
