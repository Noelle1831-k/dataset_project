/* Caption wrapping, confidence scoring and deterministic TOP-K ranking. */

#include "app.hpp"

long long char_budget(long long ms) {
    return (ms * CHARS_PER_SEC) / 1000;
}

vector<string> wrap_words(const string &text, long long budget) {
    long long width = budget > 0 ? budget : 1;
    istringstream splitter(text);
    vector<string> words;
    string word;
    while (splitter >> word) {
        words.push_back(word);
    }
    vector<string> lines;
    string current;
    for (const string &item : words) {
        if (current.empty()) {
            current = item;
            continue;
        }
        long long needed = static_cast<long long>(current.size()) + 1 +
                           static_cast<long long>(item.size());
        if (needed <= width) {
            current = current + " " + item;
        } else {
            lines.push_back(current);
            current = item;
        }
    }
    if (!current.empty()) {
        lines.push_back(current);
    }
    return lines;
}

long long segment_confidence(long long base, long long chars, long long budget) {
    long long fit = FIT_FULL;
    if (chars > budget) {
        fit = (budget * FIT_FULL) / chars;
    }
    return (base * fit) / FIT_FULL;
}

BuildResult build_captions(const Video &video) {
    BuildResult result;
    result.cues.clear();
    result.score = 0;
    result.lines = 0;
    long long conf_sum = 0;
    long long index = 0;
    vector<Segment> ordered = sorted_segs(video);
    for (const Segment &seg : ordered) {
        index += 1;
        long long span = seg.end - seg.start;
        long long budget = char_budget(span);
        long long chars = static_cast<long long>(seg.text.size());
        conf_sum += segment_confidence(video.base, chars, budget);
        vector<string> wrapped = wrap_words(seg.text, budget);
        for (size_t number = 0; number < wrapped.size(); number += 1) {
            Cue cue;
            cue.seg = index;
            cue.start = seg.start;
            cue.end = seg.end;
            cue.line = static_cast<long long>(number) + 1;
            cue.text = wrapped[number];
            result.cues.push_back(cue);
            result.lines += 1;
        }
    }
    if (!video.segs.empty()) {
        result.score = conf_sum / static_cast<long long>(video.segs.size());
    }
    return result;
}

vector<Video> rank_videos(const Store &store, long long k) {
    vector<Video> pool;
    for (const Video &video : all_videos(store)) {
        if (video.generated) {
            pool.push_back(video);
        }
    }
    sort(pool.begin(), pool.end(), [](const Video &a, const Video &b) {
        if (a.score != b.score) {
            return a.score > b.score;
        }
        if (a.lines != b.lines) {
            return a.lines > b.lines;
        }
        return a.vid < b.vid;
    });
    if (static_cast<long long>(pool.size()) > k) {
        pool.resize(static_cast<size_t>(k));
    }
    return pool;
}

vector<string> handle_top(Store &store, const vector<string> &args) {
    if (args.size() != 1u) {
        return vector<string>{"ERR ARG"};
    }
    long long k = 0;
    if (!parse_int(args[0], k)) {
        return vector<string>{"ERR ARG"};
    }
    if (k < 1 || k > TOP_LIMIT) {
        return vector<string>{"ERR ARG"};
    }
    vector<Video> ranked = rank_videos(store, k);
    vector<string> out;
    out.push_back("OK TOP " + to_string(static_cast<long long>(ranked.size())));
    long long position = 0;
    for (const Video &video : ranked) {
        position += 1;
        out.push_back("RANK " + to_string(position) + " " + video.vid + " " +
                      to_string(video.score) + " " + to_string(video.lines));
    }
    return out;
}
