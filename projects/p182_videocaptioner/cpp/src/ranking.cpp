#include "app.hpp"

int word_count(const std::string &text) {
    int count = 0;
    int index = 0;
    int length = static_cast<int>(text.size());
    while (index < length) {
        while (index < length && std::isspace(static_cast<unsigned char>(text[index]))) {
            index += 1;
        }
        if (index >= length) {
            break;
        }
        count += 1;
        while (index < length && !std::isspace(static_cast<unsigned char>(text[index]))) {
            index += 1;
        }
    }
    return count;
}

int segment_score(const Segment &seg) {
    long long span = seg.end - seg.start;
    return static_cast<int>(span * (word_count(seg.text) + 1));
}

std::vector<std::string> handle_rank(Store &st, const std::string &rest) {
    std::vector<std::string> parts = split_tokens(rest);
    if (static_cast<int>(parts.size()) != 2) {
        std::vector<std::string> bad;
        bad.push_back("ERR ARGS");
        return bad;
    }
    std::string vid;
    Video *video = nullptr;
    if (parse_name(parts[0], vid)) {
        video = get_video(st, vid);
    }
    if (video == nullptr) {
        std::vector<std::string> bad;
        bad.push_back("ERR NOVID");
        return bad;
    }
    int limit = 0;
    if (!parse_int(parts[1], limit) || limit < 1) {
        std::vector<std::string> bad;
        bad.push_back("ERR ARGS");
        return bad;
    }
    std::vector<Segment> segments = sorted_segments(*video);
    std::vector<std::pair<int, Segment> > scored;
    for (int index = 0; index < static_cast<int>(segments.size()); index += 1) {
        scored.push_back(std::make_pair(segment_score(segments[index]), segments[index]));
    }
    std::sort(scored.begin(), scored.end(),
              [](const std::pair<int, Segment> &left,
                 const std::pair<int, Segment> &right) {
                  if (left.first != right.first) {
                      return left.first > right.first;
                  }
                  if (left.second.start != right.second.start) {
                      return left.second.start < right.second.start;
                  }
                  return left.second.sid < right.second.sid;
              });
    int take = limit;
    if (take > static_cast<int>(scored.size())) {
        take = static_cast<int>(scored.size());
    }
    std::vector<std::string> lines;
    lines.push_back("OK RANK " + std::to_string(take));
    for (int index = 0; index < take; index += 1) {
        lines.push_back("TOP " + std::to_string(index + 1) + " " +
                        std::to_string(scored[index].second.sid) + " " +
                        std::to_string(scored[index].first));
    }
    return lines;
}
