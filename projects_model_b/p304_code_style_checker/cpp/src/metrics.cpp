#include "common.hpp"

using namespace std;
using namespace engine;

MetricsSummary MetricsCalculator::summarize(const vector<FileRecord> &records) const {
    MetricsSummary summary;
    vector<i64> scores;
    for (const FileRecord &record : records) {
        if (record.status == "CLEAN") {
            summary.clean += 1;
        } else if (record.status == "REVIEW") {
            summary.review += 1;
        } else if (record.status == "BLOCK") {
            summary.block += 1;
        } else {
            summary.pending += 1;
        }
        if (record.audits > 0) {
            scores.push_back(record.score);
        }
    }
    summary.files = static_cast<i64>(records.size());
    summary.audited = static_cast<i64>(scores.size());
    if (scores.empty()) {
        return summary;
    }
    sort(scores.begin(), scores.end());
    i64 total = 0;
    for (i64 value : scores) {
        total += value;
    }
    summary.avg = total / summary.audited;
    size_t middle = static_cast<size_t>(summary.audited / 2);
    if (summary.audited % 2 == 1) {
        summary.median = scores[middle];
    } else {
        summary.median = (scores[middle - 1] + scores[middle]) / 2;
    }
    summary.min = scores.front();
    summary.max = scores.back();
    return summary;
}

vector<string> engine::met_report(const Registry &registry, const vector<string> &tokens,
                                  const MetricsCalculator &calculator) {
    if (tokens.size() > 2) {
        return {"ERR ARG_COUNT"};
    }
    if (tokens.size() == 1) {
        MetricsSummary summary = calculator.summarize(registry.records());
        return {"OK REPORT files=" + to_string(summary.files)
                + " audited=" + to_string(summary.audited)
                + " clean=" + to_string(summary.clean)
                + " review=" + to_string(summary.review)
                + " block=" + to_string(summary.block)
                + " pending=" + to_string(summary.pending)
                + " avg=" + to_string(summary.avg)
                + " median=" + to_string(summary.median)
                + " min=" + to_string(summary.min)
                + " max=" + to_string(summary.max)};
    }
    DecodedText id = lex_decode_id(tokens[1]);
    if (!id.error.empty()) {
        return {"ERR " + id.error};
    }
    const FileRecord *record = registry.get(id.value);
    if (record == nullptr) {
        return {"ERR NOT_FOUND"};
    }
    return {"FILE id=" + record->file_id + " path=" + record->path
            + " lang=" + record->lang + " lines=" + to_string(record->lines)
            + " score=" + to_string(record->score) + " grade=" + record->grade
            + " status=" + record->status + " audits=" + to_string(record->audits),
            "VARS indent=" + to_string(record->indent) + " naming=" + to_string(record->naming)
            + " unused=" + to_string(record->unused) + " docs=" + to_string(record->docs)};
}
