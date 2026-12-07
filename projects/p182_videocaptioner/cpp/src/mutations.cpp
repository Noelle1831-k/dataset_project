#include "app.hpp"

static std::vector<std::string> fail(const std::string &code) {
    std::vector<std::string> lines;
    lines.push_back("ERR " + code);
    return lines;
}

std::vector<std::string> handle_video(Store &st, const std::string &rest) {
    std::vector<std::string> parts = split_head(rest, 3);
    if (static_cast<int>(parts.size()) != 3) {
        return fail("ARGS");
    }
    std::string vid;
    std::string title;
    int duration = 0;
    if (!parse_name(parts[0], vid) || !parse_name(parts[1], title)) {
        return fail("ID");
    }
    if (!parse_duration(parts[2], duration)) {
        return fail("DUR");
    }
    if (get_video(st, vid) != nullptr) {
        return fail("DUP");
    }
    if (static_cast<int>(st.order.size()) >= MAX_VIDEOS) {
        return fail("FULL");
    }
    Video video;
    video.vid = vid;
    video.title = title;
    video.duration = duration;
    video.font = "sans";
    video.size = 24;
    video.color = "white";
    add_video(st, video);
    push_video(st, vid);
    std::vector<std::string> lines;
    lines.push_back("OK VIDEO " + vid + " " + std::to_string(duration));
    return lines;
}

std::vector<std::string> handle_cap(Store &st, const std::string &rest) {
    std::vector<std::string> parts = split_head(rest, 4);
    if (static_cast<int>(parts.size()) != 4) {
        return fail("ARGS");
    }
    std::string vid;
    if (!parse_name(parts[0], vid)) {
        return fail("NOVID");
    }
    Video *video = get_video(st, vid);
    if (video == nullptr) {
        return fail("NOVID");
    }
    int start = 0;
    int end = 0;
    if (!parse_range(parts[1], parts[2], video->duration, start, end)) {
        return fail("RANGE");
    }
    std::string text;
    if (!clean_text(parts[3], text)) {
        return fail("TEXT");
    }
    if (st.seg_count >= MAX_SEGS) {
        return fail("FULL");
    }
    Segment seg;
    seg.sid = st.next_sid;
    seg.vid = video->vid;
    seg.start = start;
    seg.end = end;
    seg.text = text;
    st.next_sid += 1;
    insert_segment(st, seg);
    push_cap(st, seg.sid);
    std::vector<std::string> lines;
    lines.push_back("OK CAP " + std::to_string(seg.sid) + " " +
                    std::to_string(seg.start) + " " + std::to_string(seg.end));
    return lines;
}

std::vector<std::string> handle_drop(Store &st, const std::string &rest) {
    std::vector<std::string> parts = split_tokens(rest);
    if (static_cast<int>(parts.size()) != 1) {
        return fail("ARGS");
    }
    int sid = 0;
    if (!parse_int(parts[0], sid) || sid <= 0) {
        return fail("ARGS");
    }
    Segment removed;
    if (!remove_segment(st, sid, removed)) {
        return fail("NOSEG");
    }
    push_drop(st, removed);
    std::vector<std::string> lines;
    lines.push_back("OK DROP " + std::to_string(sid));
    return lines;
}

std::vector<std::string> handle_style(Store &st, const std::string &rest) {
    std::vector<std::string> parts = split_tokens(rest);
    if (static_cast<int>(parts.size()) != 4) {
        return fail("ARGS");
    }
    std::string vid;
    if (!parse_name(parts[0], vid)) {
        return fail("NOVID");
    }
    Video *video = get_video(st, vid);
    if (video == nullptr) {
        return fail("NOVID");
    }
    std::string font;
    std::string color;
    int size = 0;
    if (!parse_style_token(parts[1], font) || !parse_style_token(parts[3], color)) {
        return fail("ID");
    }
    if (!parse_int(parts[2], size) || size < MIN_SIZE || size > MAX_SIZE) {
        return fail("ARGS");
    }
    push_style(st, vid, video->font, video->size, video->color);
    video->font = font;
    video->size = size;
    video->color = color;
    std::vector<std::string> lines;
    lines.push_back("OK STYLE " + font + " " + std::to_string(size) + " " + color);
    return lines;
}
