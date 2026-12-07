#include "app.hpp"

bool define_style(Engine &e, const std::string &sid, int indent, int maxwidth,
                  const std::string &brace, std::string &code) {
    if (!valid_id(sid)) {
        code = "BAD_ID";
        return false;
    }
    if (!valid_brace(brace)) {
        code = "BAD_BRACE";
        return false;
    }
    if (indent < 1 || indent > 8 || maxwidth < 20 || maxwidth > 200) {
        code = "RANGE";
        return false;
    }
    if (e.styles.find(sid) != e.styles.end()) {
        code = "DUP_STYLE";
        return false;
    }
    if ((int)e.styles.size() >= MAX_STYLES) {
        code = "LIMIT";
        return false;
    }
    Style st;
    st.sid = sid;
    st.indent = indent;
    st.maxwidth = maxwidth;
    st.brace = brace;
    e.styles[sid] = st;
    code = "";
    return true;
}

bool load_buffer(Engine &e, const std::string &bid, const std::string &sid,
                 const std::string &lang, std::string &code) {
    if (!valid_id(bid)) {
        code = "BAD_ID";
        return false;
    }
    if (!valid_lang(lang)) {
        code = "BAD_LANG";
        return false;
    }
    if ((int)e.buffers.size() >= MAX_BUFFERS) {
        code = "LIMIT";
        return false;
    }
    if (e.buffers.find(bid) != e.buffers.end()) {
        code = "DUP_BUF";
        return false;
    }
    if (e.styles.find(sid) == e.styles.end()) {
        code = "NO_STYLE";
        return false;
    }
    Buffer b;
    b.bid = bid;
    b.sid = sid;
    b.lang = lang;
    b.rev = 0;
    e.buffers[bid] = b;
    code = "";
    return true;
}

Buffer *get_buffer(Engine &e, const std::string &bid) {
    std::map<std::string, Buffer>::iterator it = e.buffers.find(bid);
    if (it == e.buffers.end()) {
        return NULL;
    }
    return &it->second;
}

Style *style_of(Engine &e, Buffer *b) {
    if (b == NULL) {
        return NULL;
    }
    std::map<std::string, Style>::iterator it = e.styles.find(b->sid);
    if (it == e.styles.end()) {
        return NULL;
    }
    return &it->second;
}

long long total_chars(Buffer *b) {
    long long total = 0;
    for (size_t i = 0; i < b->lines.size(); i += 1) {
        total += (long long)b->lines[i].size();
    }
    return total;
}
