#include "common.hpp"

using namespace std;
using namespace engine;

namespace {
string filter_error(Status status) {
    return status == Status::Range ? "ERR RANGE" : "ERR ARG";
}

void sort_rows(vector<Study> &rows) {
    sort(rows.begin(), rows.end(), [](const Study &left, const Study &right) {
        i64 left_score = dom_score(left);
        i64 right_score = dom_score(right);
        if (left_score != right_score) {
            return left_score > right_score;
        }
        return left.ident < right.ident;
    });
}

bool matches(const Study &study, const Filter &filter) {
    i64 score = dom_score(study);
    if (filter.modality && study.modality != *filter.modality) {
        return false;
    }
    if (filter.region && study.region != *filter.region) {
        return false;
    }
    if (filter.status && dom_status(study) != *filter.status) {
        return false;
    }
    if (filter.min_score && score < *filter.min_score) {
        return false;
    }
    if (filter.max_score && score > *filter.max_score) {
        return false;
    }
    return true;
}
}  // namespace

Status engine::srch_parse_filter(const Fields &fields, Filter &filter) {
    if (fields.find("modality") != fields.end()) {
        if (!dom_has(MODALITIES, fields.at("modality"))) {
            return Status::BadArg;
        }
        filter.modality = fields.at("modality");
    }
    if (fields.find("region") != fields.end()) {
        if (!dom_has(REGIONS, fields.at("region"))) {
            return Status::BadArg;
        }
        filter.region = fields.at("region");
    }
    if (fields.find("status") != fields.end()) {
        const string &value = fields.at("status");
        if (value != "REGISTERED" && value != "ANALYZED") {
            return Status::BadArg;
        }
        filter.status = value;
    }
    if (fields.find("minScore") != fields.end()) {
        i64 value = 0;
        if (!lex_decode_uint(fields.at("minScore"), value)) {
            return Status::BadArg;
        }
        filter.min_score = value;
    }
    if (fields.find("maxScore") != fields.end()) {
        i64 value = 0;
        if (!lex_decode_uint(fields.at("maxScore"), value)) {
            return Status::BadArg;
        }
        filter.max_score = value;
    }
    i64 low = filter.min_score ? *filter.min_score : 0;
    i64 high = filter.max_score ? *filter.max_score : 9999;
    if (low > high) {
        return Status::Range;
    }
    return Status::Ok;
}

vector<string> engine::srch_filter(const Registry &registry, const Fields &fields) {
    Filter filter;
    Status status = srch_parse_filter(fields, filter);
    if (status != Status::Ok) {
        return {filter_error(status)};
    }
    vector<Study> rows;
    for (const Study &study : registry.studies()) {
        if (matches(study, filter)) {
            rows.push_back(study);
        }
    }
    sort_rows(rows);
    vector<string> lines{"OK FILTER count=" + to_string(rows.size())};
    for (const Study &study : rows) {
        i64 score = dom_score(study);
        lines.push_back("STUDY id=" + study.ident + " modality=" + study.modality +
                        " region=" + study.region + " quality=" +
                        to_string(study.quality) + " score=" + to_string(score) +
                        " grade=" + dom_grade(score) + " status=" +
                        dom_status(study));
    }
    return lines;
}

vector<string> engine::srch_leaderboard(const Registry &registry, i64 top,
                                        const Fields &fields) {
    Filter filter;
    Status status = srch_parse_filter(fields, filter);
    if (status != Status::Ok) {
        return {filter_error(status)};
    }
    vector<Study> rows;
    for (const Study &study : registry.studies()) {
        if (matches(study, filter)) {
            rows.push_back(study);
        }
    }
    if (rows.empty()) {
        return {"ERR EMPTY"};
    }
    sort_rows(rows);
    size_t shown = min<size_t>(static_cast<size_t>(top), rows.size());
    vector<string> lines{"OK LEADERBOARD count=" + to_string(shown)};
    for (size_t index = 0; index < shown; ++index) {
        const Study &study = rows[index];
        i64 score = dom_score(study);
        lines.push_back("RANK n=" + to_string(index + 1) + " id=" + study.ident +
                        " modality=" + study.modality + " score=" +
                        to_string(score) + " grade=" + dom_grade(score));
    }
    return lines;
}
