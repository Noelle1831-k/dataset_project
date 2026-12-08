#include "common.hpp"

#include <algorithm>

namespace engine {

ReportSummary summarize(const std::vector<Clip> &clips) {
    const std::size_t count = clips.size();
    if (count == 0) {
        return ReportSummary{0, 0, 0, 0, 0, 0, 0, 0, 0};
    }
    std::vector<i64> lengths;
    lengths.reserve(count);
    i64 total_len = 0;
    i64 total_score = 0;
    i64 long_count = 0;
    for (const Clip &clip : clips) {
        lengths.push_back(clip.length_ms());
        total_len += clip.length_ms();
        total_score += clip.score_bp;
        if (clip.is_long()) {
            ++long_count;
        }
    }
    std::sort(lengths.begin(), lengths.end());
    const i64 mean_len = total_len / static_cast<i64>(count);
    i64 median_len = 0;
    if (count % 2 == 1) {
        median_len = lengths[count / 2];
    } else {
        median_len = (lengths[count / 2 - 1] + lengths[count / 2]) / 2;
    }
    const std::size_t p90_index = ((count - 1) * 90) / 100;
    return ReportSummary{
        static_cast<i64>(count), total_len, mean_len, median_len,
        lengths[p90_index], lengths.front(), lengths.back(),
        total_score / static_cast<i64>(count), long_count
    };
}

std::vector<std::string> render_report(const std::vector<Clip> &clips) {
    const ReportSummary stats = summarize(clips);
    return {
        "OK REPORT count=" + std::to_string(stats.count) +
        " total_len=" + std::to_string(stats.total_len) +
        " mean_len=" + std::to_string(stats.mean_len) +
        " median_len=" + std::to_string(stats.median_len) +
        " p90_len=" + std::to_string(stats.p90_len) +
        " min_len=" + std::to_string(stats.min_len) +
        " max_len=" + std::to_string(stats.max_len) +
        " avg_score=" + std::to_string(stats.avg_score) +
        " long_clips=" + std::to_string(stats.long_clips)
    };
}

std::string render_clip(const Clip &clip) {
    return "CLIP id=" + clip.id + " source=" + clip.source +
           " start=" + std::to_string(clip.start_ms) +
           " end=" + std::to_string(clip.end_ms) +
           " len=" + std::to_string(clip.length_ms()) +
           " priority=" + std::to_string(clip.priority) +
           " score=" + std::to_string(clip.score_bp);
}

std::vector<std::string> render_filter(std::size_t total,
                                       const std::vector<Clip> &rows) {
    std::vector<std::string> lines = {
        "OK FILTER total=" + std::to_string(total) +
        " shown=" + std::to_string(rows.size())
    };
    for (const Clip &clip : rows) {
        lines.push_back(render_clip(clip));
    }
    return lines;
}

std::vector<std::string> render_inspect(const Clip &clip,
                                        std::size_t revision) {
    return {
        "OK INSPECT id=" + clip.id + " source=" + clip.source +
        " start=" + std::to_string(clip.start_ms) +
        " end=" + std::to_string(clip.end_ms) +
        " len=" + std::to_string(clip.length_ms()) +
        " priority=" + std::to_string(clip.priority) +
        " score=" + std::to_string(clip.score_bp) +
        " rev=" + std::to_string(revision)
    };
}

}  // namespace engine
