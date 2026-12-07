#include "app.hpp"

static void push_entry(Store &st, const HistoryEntry &entry) {
    st.history.push_back(entry);
    while (static_cast<int>(st.history.size()) > MAX_HISTORY) {
        st.history.erase(st.history.begin());
    }
}

void push_video(Store &st, const std::string &vid) {
    HistoryEntry entry{};
    entry.kind = KIND_VIDEO;
    entry.vid = vid;
    push_entry(st, entry);
}

void push_cap(Store &st, int sid) {
    HistoryEntry entry{};
    entry.kind = KIND_CAP;
    entry.sid = sid;
    push_entry(st, entry);
}

void push_drop(Store &st, const Segment &seg) {
    HistoryEntry entry{};
    entry.kind = KIND_DROP;
    entry.sid = seg.sid;
    entry.seg = seg;
    entry.has_seg = true;
    push_entry(st, entry);
}

void push_style(Store &st, const std::string &vid, const std::string &font,
                int size, const std::string &color) {
    HistoryEntry entry{};
    entry.kind = KIND_STYLE;
    entry.vid = vid;
    entry.font = font;
    entry.size = size;
    entry.color = color;
    push_entry(st, entry);
}

std::vector<std::string> handle_undo(Store &st) {
    std::vector<std::string> lines;
    if (st.history.empty()) {
        lines.push_back("ERR UNDO");
        return lines;
    }
    HistoryEntry entry = st.history.back();
    st.history.pop_back();
    if (entry.kind == KIND_VIDEO) {
        drop_video(st, entry.vid);
        lines.push_back("OK UNDO VIDEO " + entry.vid);
        return lines;
    }
    if (entry.kind == KIND_CAP) {
        Segment removed;
        remove_segment(st, entry.sid, removed);
        lines.push_back("OK UNDO CAP");
        return lines;
    }
    if (entry.kind == KIND_DROP) {
        insert_segment(st, entry.seg);
        lines.push_back("OK UNDO DROP");
        return lines;
    }
    Video *video = get_video(st, entry.vid);
    if (video == nullptr) {
        lines.push_back("ERR NOVID");
        return lines;
    }
    video->font = entry.font;
    video->size = entry.size;
    video->color = entry.color;
    lines.push_back("OK UNDO STYLE");
    return lines;
}
