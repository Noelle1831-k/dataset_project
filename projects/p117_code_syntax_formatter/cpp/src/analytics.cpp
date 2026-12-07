#include "app.hpp"

void find_issues(Buffer *b, const Style &st,
                 std::vector<std::pair<int, std::string> > &found) {
    found.clear();
    for (size_t idx = 0; idx < b->lines.size(); idx += 1) {
        const std::string &line = b->lines[idx];
        if (trim_copy(line).empty()) {
            continue;
        }
        std::vector<std::string> codes;
        if (line.find('\t') != std::string::npos) {
            codes.push_back("TABS");
        }
        std::string right = line;
        while (!right.empty() && (right[right.size() - 1] == ' ' ||
                                  right[right.size() - 1] == '\t')) {
            right.erase(right.size() - 1);
        }
        if (right != line) {
            codes.push_back("TRAILING");
        }
        if ((int)line.size() > st.maxwidth) {
            codes.push_back("LONG");
        }
        size_t lead = 0;
        while (lead < line.size() && line[lead] == ' ') {
            lead += 1;
        }
        if (lead > 0 && (int)(lead % (size_t)st.indent) != 0) {
            codes.push_back("INDENT");
        }
        std::string trimmed = trim_copy(line);
        if (st.brace == "allman") {
            if (trimmed != "{" && !trimmed.empty() &&
                trimmed[trimmed.size() - 1] == '{') {
                codes.push_back("BRACE");
            }
        } else if (trimmed == "{") {
            codes.push_back("BRACE");
        }
        std::sort(codes.begin(), codes.end());
        for (size_t c = 0; c < codes.size(); c += 1) {
            found.push_back(std::make_pair((int)idx + 1, codes[c]));
        }
    }
}

long long issue_count(Engine &e, Buffer *b) {
    Style *st = style_of(e, b);
    if (st == NULL) {
        return 0;
    }
    std::vector<std::pair<int, std::string> > found;
    find_issues(b, *st, found);
    return (long long)found.size();
}

void build_rows(Engine &e, const std::vector<Buffer *> &buffers,
                std::vector<Row> &rows) {
    rows.clear();
    for (size_t i = 0; i < buffers.size(); i += 1) {
        Row row;
        row.buf = buffers[i];
        row.lines = (long long)buffers[i]->lines.size();
        row.chars = total_chars(buffers[i]);
        row.issues = issue_count(e, buffers[i]);
        rows.push_back(row);
    }
}

Stats compute_stats(Engine &e) {
    Stats st;
    st.buffers = (long long)e.buffers.size();
    st.styles = (long long)e.styles.size();
    st.lines = 0;
    st.chars = 0;
    st.mean = 0;
    st.median = 0;
    st.biggest = 0;
    std::vector<long long> sizes;
    std::map<std::string, Buffer>::iterator it = e.buffers.begin();
    while (it != e.buffers.end()) {
        Buffer *b = &it->second;
        long long n = (long long)b->lines.size();
        st.lines += n;
        st.chars += total_chars(b);
        sizes.push_back(n);
        it++;
    }
    if (st.buffers > 0) {
        std::sort(sizes.begin(), sizes.end());
        st.mean = st.lines / st.buffers;
        st.biggest = sizes[sizes.size() - 1];
        long long half = st.buffers / 2;
        if (st.buffers % 2 == 1) {
            st.median = sizes[(size_t)half];
        } else {
            st.median = (sizes[(size_t)(half - 1)] + sizes[(size_t)half]) / 2;
        }
    }
    return st;
}
