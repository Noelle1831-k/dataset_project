#include "app.hpp"

static const char *KW_PY[] = {"def", "return", "import", "for", "in", "if", "else",
    "elif", "while", "class", "None", "True", "False", "not", "with"};
static const char *KW_JS[] = {"const", "let", "var", "function", "return", "if",
    "else", "for", "while", "class", "new", "typeof", "null", "true", "false"};
static const char *KW_CPP[] = {"int", "return", "if", "else", "for", "while",
    "class", "struct", "const", "void", "using", "namespace", "std", "true",
    "false", "auto"};
static const char *KW_C[] = {"int", "return", "if", "else", "for", "while",
    "struct", "const", "void", "char", "unsigned", "long", "static", "true",
    "false"};
static const char *KW_GO[] = {"func", "return", "if", "else", "for", "range",
    "var", "const", "type", "struct", "package", "import", "map", "true", "false"};
static const char *KW_RS[] = {"fn", "let", "mut", "return", "if", "else", "for",
    "while", "struct", "impl", "match", "use", "pub", "true", "false"};
static const char *KW_JAVA[] = {"public", "private", "static", "void", "class",
    "int", "return", "if", "else", "for", "while", "new", "true", "false"};
static const char *KW_SH[] = {"if", "then", "else", "fi", "for", "do", "done",
    "echo", "exit", "while"};

static bool in_table(const char *const *table, size_t size, const std::string &word) {
    for (size_t i = 0; i < size; i += 1) {
        if (word == table[i]) {
            return true;
        }
    }
    return false;
}

bool is_keyword(const std::string &lang, const std::string &word) {
    if (lang == "py") {
        return in_table(KW_PY, sizeof(KW_PY) / sizeof(KW_PY[0]), word);
    }
    if (lang == "js") {
        return in_table(KW_JS, sizeof(KW_JS) / sizeof(KW_JS[0]), word);
    }
    if (lang == "cpp") {
        return in_table(KW_CPP, sizeof(KW_CPP) / sizeof(KW_CPP[0]), word);
    }
    if (lang == "c") {
        return in_table(KW_C, sizeof(KW_C) / sizeof(KW_C[0]), word);
    }
    if (lang == "go") {
        return in_table(KW_GO, sizeof(KW_GO) / sizeof(KW_GO[0]), word);
    }
    if (lang == "rs") {
        return in_table(KW_RS, sizeof(KW_RS) / sizeof(KW_RS[0]), word);
    }
    if (lang == "java") {
        return in_table(KW_JAVA, sizeof(KW_JAVA) / sizeof(KW_JAVA[0]), word);
    }
    return in_table(KW_SH, sizeof(KW_SH) / sizeof(KW_SH[0]), word);
}

static bool has_nonspace(const std::string &text) {
    for (size_t i = 0; i < text.size(); i += 1) {
        if (text[i] != ' ' && text[i] != '\t') {
            return true;
        }
    }
    return false;
}

static std::string rstrip_ws(const std::string &text) {
    size_t end = text.size();
    while (end > 0 && (text[end - 1] == ' ' || text[end - 1] == '\t')) {
        end -= 1;
    }
    return text.substr(0, end);
}

static std::string lstrip_ws(const std::string &text) {
    size_t begin = 0;
    while (begin < text.size() && (text[begin] == ' ' || text[begin] == '\t')) {
        begin += 1;
    }
    return text.substr(begin);
}

static std::string lower_text(const std::string &text) {
    std::string out = text;
    for (size_t i = 0; i < out.size(); i += 1) {
        char ch = out[i];
        if (ch >= 'A' && ch <= 'Z') {
            out[i] = static_cast<char>(ch - 'A' + 'a');
        }
    }
    return out;
}

std::vector<ListRow> query_list(Store &st, const std::string &lang) {
    std::vector<std::string> ids = store_ids(st);
    std::sort(ids.begin(), ids.end());
    std::vector<ListRow> rows;
    for (size_t i = 0; i < ids.size(); i += 1) {
        Snippet *snip = store_get(st, ids[i]);
        if (snip == NULL) {
            continue;
        }
        if (lang != "*" && snip->lang != lang) {
            continue;
        }
        ListRow row;
        row.id = snip->id;
        row.lang = snip->lang;
        row.lines = static_cast<int>(snip->body.size());
        row.tags = "-";
        if (!snip->tags.empty()) {
            row.tags = "";
            for (size_t j = 0; j < snip->tags.size(); j += 1) {
                if (j > 0) {
                    row.tags += ",";
                }
                row.tags += snip->tags[j];
            }
        }
        row.title = render_title(snip->title);
        rows.push_back(row);
    }
    return rows;
}

std::vector<SearchRow> query_search(Store &st, const std::string &term) {
    std::string needle = lower_text(term);
    std::vector<std::string> ids = store_ids(st);
    std::sort(ids.begin(), ids.end());
    std::vector<SearchRow> rows;
    for (size_t i = 0; i < ids.size(); i += 1) {
        Snippet *snip = store_get(st, ids[i]);
        if (snip == NULL) {
            continue;
        }
        bool hit = lower_text(render_title(snip->title)).find(needle) != std::string::npos;
        for (size_t j = 0; !hit && j < snip->tags.size(); j += 1) {
            if (snip->tags[j].find(needle) != std::string::npos) {
                hit = true;
            }
        }
        for (size_t j = 0; !hit && j < snip->body.size(); j += 1) {
            if (lower_text(snip->body[j]).find(needle) != std::string::npos) {
                hit = true;
            }
        }
        if (hit) {
            SearchRow row;
            row.id = snip->id;
            row.lang = snip->lang;
            row.title = render_title(snip->title);
            rows.push_back(row);
        }
    }
    return rows;
}

std::string expand_tabs(const std::string &line) {
    std::string out;
    int col = 0;
    for (size_t i = 0; i < line.size(); i += 1) {
        char ch = line[i];
        if (ch == '\t') {
            int pad = 4 - (col % 4);
            out.append(static_cast<size_t>(pad), ' ');
            col += pad;
        } else {
            out += std::string(1, ch);
            col += 1;
        }
    }
    return out;
}

std::vector<std::string> wrap_line(const std::string &line, int width) {
    std::vector<std::string> chunks;
    if (width <= 0 || static_cast<int>(line.size()) <= width) {
        chunks.push_back(line);
        return chunks;
    }
    int lead = 0;
    while (lead < static_cast<int>(line.size()) && line[static_cast<size_t>(lead)] == ' ') {
        lead += 1;
    }
    std::string pad(static_cast<size_t>(lead + 4), ' ');
    std::string rest = line;
    while (static_cast<int>(rest.size()) > width) {
        int cut = -1;
        for (int i = width; i >= 0; i -= 1) {
            if (rest[static_cast<size_t>(i)] == ' ') {
                cut = i;
                break;
            }
        }
        if (cut < 1) {
            cut = width;
        }
        std::string head = rstrip_ws(rest.substr(0, static_cast<size_t>(cut)));
        std::string tail = lstrip_ws(rest.substr(static_cast<size_t>(cut)));
        if (tail.empty()) {
            if (!head.empty()) {
                chunks.push_back(head);
            }
            rest = "";
            break;
        }
        if (head.empty()) {
            rest = tail;
            continue;
        }
        chunks.push_back(head);
        rest = pad + tail;
    }
    if (has_nonspace(rest)) {
        chunks.push_back(rstrip_ws(rest));
    }
    return chunks;
}

std::string highlight_line(const std::string &line, const std::string &lang) {
    std::string out;
    std::string comment = "//";
    if (lang == "py" || lang == "sh") {
        comment = "#";
    }
    int n = static_cast<int>(line.size());
    int i = 0;
    while (i < n) {
        char ch = line[static_cast<size_t>(i)];
        if (comment == "#" && ch == '#') {
            out += "{#" + line.substr(static_cast<size_t>(i)) + "#}";
            break;
        }
        if (comment == "//" && ch == '/' && i + 1 < n && line[static_cast<size_t>(i + 1)] == '/') {
            out += "{#" + line.substr(static_cast<size_t>(i)) + "#}";
            break;
        }
        if (ch == '"' || ch == '\'') {
            int j = static_cast<int>(line.find(ch, static_cast<size_t>(i + 1)));
            if (j < 0) {
                j = n - 1;
            }
            out += "<<" + line.substr(static_cast<size_t>(i), static_cast<size_t>(j - i + 1)) + ">>";
            i = j + 1;
            continue;
        }
        if (ch >= '0' && ch <= '9') {
            int j = i;
            while (j < n) {
                char spot = line[static_cast<size_t>(j)];
                if ((spot >= '0' && spot <= '9') || spot == '.') {
                    j += 1;
                } else {
                    break;
                }
            }
            out += "((" + line.substr(static_cast<size_t>(i), static_cast<size_t>(j - i)) + "))";
            i = j;
            continue;
        }
        bool alpha = ch == '_' || (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z');
        if (alpha) {
            int j = i;
            while (j < n) {
                char spot = line[static_cast<size_t>(j)];
                bool ok = spot == '_' || (spot >= 'a' && spot <= 'z')
                    || (spot >= 'A' && spot <= 'Z') || (spot >= '0' && spot <= '9');
                if (!ok) {
                    break;
                }
                j += 1;
            }
            std::string word = line.substr(static_cast<size_t>(i), static_cast<size_t>(j - i));
            if (is_keyword(lang, word)) {
                out += "[[" + word + "]]";
            } else {
                out += word;
            }
            i = j;
            continue;
        }
        out += std::string(1, ch);
        i += 1;
    }
    return out;
}

std::vector<std::string> format_body(const Snippet &snip, int width,
                                     const std::string &mode) {
    std::vector<std::string> out;
    int blank_run = 0;
    for (size_t i = 0; i < snip.body.size(); i += 1) {
        std::string line = rstrip_ws(expand_tabs(snip.body[i]));
        if (line.empty()) {
            blank_run += 1;
            if (blank_run > 1) {
                continue;
            }
        } else {
            blank_run = 0;
        }
        std::vector<std::string> parts = wrap_line(line, width);
        for (size_t j = 0; j < parts.size(); j += 1) {
            out.push_back(parts[j]);
        }
    }
    while (!out.empty() && !has_nonspace(out.back())) {
        out.pop_back();
    }
    if (mode == "hl") {
        for (size_t i = 0; i < out.size(); i += 1) {
            out[i] = highlight_line(out[i], snip.lang);
        }
    }
    return out;
}
