#include "app.hpp"

bool ordered_segments(Store &st, const std::string &vid,
                      std::vector<Segment> &out) {
    Video *video = get_video(st, vid);
    if (video == nullptr) {
        return false;
    }
    out = sorted_segments(*video);
    return true;
}

static std::vector<std::string> seg_lines(const std::vector<Segment> &segments) {
    std::vector<std::string> lines;
    for (int index = 0; index < static_cast<int>(segments.size()); index += 1) {
        const Segment &seg = segments[index];
        lines.push_back("SEG " + std::to_string(seg.sid) + " " +
                        std::to_string(seg.start) + " " + std::to_string(seg.end) +
                        " " + seg.text);
    }
    return lines;
}

std::vector<std::string> handle_list(Store &st, const std::string &rest) {
    std::vector<std::string> parts = split_tokens(rest);
    if (static_cast<int>(parts.size()) != 1) {
        std::vector<std::string> bad;
        bad.push_back("ERR ARGS");
        return bad;
    }
    std::string vid;
    std::vector<Segment> segments;
    if (!parse_name(parts[0], vid) || !ordered_segments(st, vid, segments)) {
        std::vector<std::string> bad;
        bad.push_back("ERR NOVID");
        return bad;
    }
    std::vector<std::string> lines;
    lines.push_back("OK LIST " + std::to_string(segments.size()));
    std::vector<std::string> body = seg_lines(segments);
    lines.insert(lines.end(), body.begin(), body.end());
    return lines;
}

std::vector<std::string> handle_find(Store &st, const std::string &rest) {
    std::vector<std::string> parts = split_head(rest, 2);
    if (static_cast<int>(parts.size()) != 2) {
        std::vector<std::string> bad;
        bad.push_back("ERR ARGS");
        return bad;
    }
    std::string vid;
    std::vector<Segment> segments;
    if (!parse_name(parts[0], vid) || !ordered_segments(st, vid, segments)) {
        std::vector<std::string> bad;
        bad.push_back("ERR NOVID");
        return bad;
    }
    std::string needle;
    std::vector<std::string> words = split_tokens(parts[1]);
    for (int index = 0; index < static_cast<int>(words.size()); index += 1) {
        if (!needle.empty()) {
            needle.push_back(' ');
        }
        needle += words[index];
    }
    std::transform(needle.begin(), needle.end(), needle.begin(),
                   [](unsigned char ch) { return static_cast<char>(std::tolower(ch)); });
    if (needle.empty()) {
        std::vector<std::string> bad;
        bad.push_back("ERR ARGS");
        return bad;
    }
    std::vector<Segment> hits;
    for (int index = 0; index < static_cast<int>(segments.size()); index += 1) {
        std::string text = segments[index].text;
        std::transform(text.begin(), text.end(), text.begin(),
                       [](unsigned char ch) { return static_cast<char>(std::tolower(ch)); });
        if (text.find(needle) != std::string::npos) {
            hits.push_back(segments[index]);
        }
    }
    std::vector<std::string> lines;
    lines.push_back("OK FIND " + std::to_string(hits.size()));
    std::vector<std::string> body = seg_lines(hits);
    lines.insert(lines.end(), body.begin(), body.end());
    return lines;
}
