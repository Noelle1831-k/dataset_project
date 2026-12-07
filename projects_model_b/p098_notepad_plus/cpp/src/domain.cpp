#include "common.hpp"

namespace engine {

static bool whitespace(char ch) {
    return ch == ' ' || ch == '\n' || ch == '\r' || ch == '\t';
}

Document dom_make(const std::string &id, const std::string &title,
                  const std::string &theme, Lifecycle status,
                  const std::string &text) {
    Document doc;
    doc.id = id;
    doc.title = title;
    doc.theme = theme;
    doc.status = status;
    doc.text = text;
    doc.revision = 0;
    return doc;
}

i64 dom_chars(const Document &doc) {
    return static_cast<i64>(doc.text.size());
}

i64 dom_words(const Document &doc) {
    i64 total = 0;
    bool inside = false;
    for (char ch : doc.text) {
        if (whitespace(ch)) {
            inside = false;
        } else if (!inside) {
            inside = true;
            total += 1;
        }
    }
    return total;
}

i64 dom_lines(const Document &doc) {
    if (doc.text.empty()) {
        return 0;
    }
    i64 total = 1;
    for (char ch : doc.text) {
        if (ch == '\n') {
            total += 1;
        }
    }
    return total;
}

i64 dom_score(const Document &doc) {
    return dom_chars(doc) + 4 * dom_words(doc) + 2 * doc.revision;
}

const char *dom_life_name(Lifecycle status) {
    return status == Lifecycle::Archived ? "archived" : "active";
}

Lifecycle dom_life_from(const std::string &value) {
    return value == "archived" ? Lifecycle::Archived : Lifecycle::Active;
}

std::string dom_canonical(const Document &doc) {
    std::ostringstream out;
    out << "id=" << doc.id << " title=" << doc.title << " theme=" << doc.theme
        << " status=" << dom_life_name(doc.status) << " rev=" << doc.revision
        << " chars=" << dom_chars(doc) << " words=" << dom_words(doc)
        << " score=" << dom_score(doc);
    return out.str();
}

}  // namespace engine
