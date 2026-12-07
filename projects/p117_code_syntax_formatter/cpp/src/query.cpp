#include "app.hpp"

void select_lang(Engine &e, const std::string &lang,
                 std::vector<Buffer *> &out) {
    out.clear();
    std::map<std::string, Buffer>::iterator it = e.buffers.begin();
    while (it != e.buffers.end()) {
        Buffer *b = &it->second;
        if (lang == "*" || b->lang == lang) {
            out.push_back(b);
        }
        it++;
    }
}

bool valid_filter(const std::string &lang) {
    if (lang == "*") {
        return true;
    }
    return valid_lang(lang);
}

void styles_in_use(Engine &e, std::vector<std::string> &out) {
    out.clear();
    std::map<std::string, Style>::iterator it = e.styles.begin();
    while (it != e.styles.end()) {
        out.push_back(it->first);
        it++;
    }
}

long long line_matches(Buffer *b, const std::string &needle) {
    long long hits = 0;
    for (size_t i = 0; i < b->lines.size(); i += 1) {
        if (b->lines[i].find(needle) != std::string::npos) {
            hits += 1;
        }
    }
    return hits;
}

long long revision_span(Engine &e) {
    long long total = 0;
    std::map<std::string, Buffer>::iterator it = e.buffers.begin();
    while (it != e.buffers.end()) {
        total += it->second.rev;
        it++;
    }
    return total;
}
