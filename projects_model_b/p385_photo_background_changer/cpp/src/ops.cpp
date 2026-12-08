#include "common.hpp"

using namespace std;
using namespace engine;

namespace engine {

namespace {

OperationResult failure(Status status) {
    OperationResult result;
    result.status = status;
    return result;
}

OperationResult success(vector<string> lines) {
    OperationResult result;
    result.lines = std::move(lines);
    return result;
}

Status resolve_photo(Registry &registry,
                     const map<string, string> &pairs, Photo *&photo) {
    auto found = pairs.find("id");
    if (found == pairs.end() || !lex_identifier(found->second)) {
        return Status::BadArg;
    }
    photo = reg_get(registry, found->second);
    return photo == nullptr ? Status::NotFound : Status::Ok;
}

void commit(Photo &photo, Journal &journal, bool edited = true) {
    photo.version += 1;
    if (edited) {
        photo.state = "edited";
    }
    jrn_record(journal, photo);
}

vector<string> alerts(const Photo &photo) {
    if (photo.score < 5000) {
        return {"ALERT LOW_CONFIDENCE"};
    }
    return {};
}

}  // namespace

OperationResult ops_register(Registry &registry, Journal &journal,
                             const map<string, string> &pairs) {
    const vector<string> fields{"id", "width", "height", "subject_px", "bg_style"};
    Status status = lex_check_keys(pairs, fields);
    if (status != Status::Ok) return failure(status);
    status = lex_require_keys(pairs, fields);
    if (status != Status::Ok) return failure(status);
    auto identifier = pairs.find("id");
    if (!lex_identifier(identifier->second)) return failure(Status::BadArg);
    i64 width = 0;
    i64 height = 0;
    i64 subject_px = 0;
    status = lex_decode_int(pairs.at("width"), 1, MAX_SIDE, width);
    if (status != Status::Ok) return failure(status);
    status = lex_decode_int(pairs.at("height"), 1, MAX_SIDE, height);
    if (status != Status::Ok) return failure(status);
    status = lex_decode_int(pairs.at("subject_px"), 0, width * height,
                            subject_px);
    if (status != Status::Ok) return failure(status);
    string style;
    status = lex_decode_enum(pairs.at("bg_style"), {"color", "blur", "gradient"},
                             style);
    if (status != Status::Ok) return failure(status);
    if (reg_get(registry, identifier->second) != nullptr) {
        return failure(Status::Duplicate);
    }
    Photo photo = dom_make_photo(identifier->second, width, height, subject_px,
                                 style);
    if (!reg_add(registry, photo)) return failure(Status::Range);
    jrn_record(journal, photo);
    const i64 base = dom_coverage_bp(subject_px, width * height);
    return success({"OK REGISTER id=" + photo.photo_id +
                    " score=" + to_string(photo.score) +
                    " coverage_bp=" + to_string(base)});
}

OperationResult ops_mask(Registry &registry, Journal &journal,
                         const map<string, string> &pairs) {
    const vector<string> fields{"id", "x", "y", "w", "h", "op"};
    Status status = lex_check_keys(pairs, fields);
    if (status != Status::Ok) return failure(status);
    status = lex_require_keys(pairs, fields);
    if (status != Status::Ok) return failure(status);
    Photo *photo = nullptr;
    status = resolve_photo(registry, pairs, photo);
    if (status != Status::Ok) return failure(status);
    i64 x = 0;
    i64 y = 0;
    i64 w = 0;
    i64 h = 0;
    status = lex_decode_int(pairs.at("x"), 0, MAX_SIDE - 1, x);
    if (status != Status::Ok) return failure(status);
    status = lex_decode_int(pairs.at("y"), 0, MAX_SIDE - 1, y);
    if (status != Status::Ok) return failure(status);
    status = lex_decode_int(pairs.at("w"), 1, MAX_SIDE, w);
    if (status != Status::Ok) return failure(status);
    status = lex_decode_int(pairs.at("h"), 1, MAX_SIDE, h);
    if (status != Status::Ok) return failure(status);
    string operation;
    status = lex_decode_enum(pairs.at("op"), {"add", "cut"}, operation);
    if (status != Status::Ok) return failure(status);
    if (x >= photo->width || y >= photo->height) return failure(Status::Range);
    const i64 right = min(photo->width, x + w);
    const i64 bottom = min(photo->height, y + h);
    const i64 area = (right - x) * (bottom - y);
    if (area <= 0) return failure(Status::Range);
    if (operation == "add") {
        photo->mask_px = min(dom_total_px(*photo), photo->mask_px + area);
    } else {
        photo->mask_px = max<i64>(0, photo->mask_px - area);
    }
    photo->score = dom_score_for_mask(photo->mask_px, photo->subject_px);
    commit(*photo, journal);
    vector<string> lines{"OK MASK id=" + photo->photo_id +
                         " mask_px=" + to_string(photo->mask_px) +
                         " score=" + to_string(photo->score) +
                         " state=" + photo->state};
    for (const string &alert : alerts(*photo)) lines.push_back(alert);
    return success(lines);
}

OperationResult ops_replace(Registry &registry, Journal &journal,
                            const map<string, string> &pairs) {
    const vector<string> fields{"id", "bg_style"};
    Status status = lex_check_keys(pairs, fields);
    if (status != Status::Ok) return failure(status);
    status = lex_require_keys(pairs, fields);
    if (status != Status::Ok) return failure(status);
    Photo *photo = nullptr;
    status = resolve_photo(registry, pairs, photo);
    if (status != Status::Ok) return failure(status);
    string style;
    status = lex_decode_enum(pairs.at("bg_style"), {"color", "blur", "gradient"},
                             style);
    if (status != Status::Ok) return failure(status);
    if (photo->mask_px == 0) return failure(Status::Empty);
    photo->bg_style = style;
    commit(*photo, journal);
    const i64 replaced = dom_total_px(*photo) - photo->mask_px;
    vector<string> lines{"OK REPLACE id=" + photo->photo_id +
                         " bg_style=" + style +
                         " replaced_px=" + to_string(replaced) +
                         " score=" + to_string(photo->score)};
    for (const string &alert : alerts(*photo)) lines.push_back(alert);
    return success(lines);
}

OperationResult ops_refine(Registry &registry, Journal &journal,
                           const map<string, string> &pairs) {
    const vector<string> fields{"id", "radius", "tolerance"};
    Status status = lex_check_keys(pairs, fields);
    if (status != Status::Ok) return failure(status);
    status = lex_require_keys(pairs, fields);
    if (status != Status::Ok) return failure(status);
    Photo *photo = nullptr;
    status = resolve_photo(registry, pairs, photo);
    if (status != Status::Ok) return failure(status);
    i64 radius = 0;
    i64 tolerance = 0;
    status = lex_decode_int(pairs.at("radius"), 0, 20, radius);
    if (status != Status::Ok) return failure(status);
    status = lex_decode_int(pairs.at("tolerance"), 0, 100, tolerance);
    if (status != Status::Ok) return failure(status);
    photo->radius = radius;
    photo->tolerance = tolerance;
    photo->score = dom_score_after_refine(photo->score, radius, tolerance);
    commit(*photo, journal);
    vector<string> lines{"OK REFINE id=" + photo->photo_id +
                         " radius=" + to_string(radius) +
                         " tolerance=" + to_string(tolerance) +
                         " score=" + to_string(photo->score)};
    for (const string &alert : alerts(*photo)) lines.push_back(alert);
    return success(lines);
}

OperationResult ops_rollback(Registry &registry, Journal &journal,
                             const map<string, string> &pairs) {
    const vector<string> fields{"id", "steps"};
    Status status = lex_check_keys(pairs, fields);
    if (status != Status::Ok) return failure(status);
    Photo *photo = nullptr;
    status = resolve_photo(registry, pairs, photo);
    if (status != Status::Ok) return failure(status);
    const string step_text = pairs.count("steps") > 0 ? pairs.at("steps") : "1";
    i64 steps = 0;
    status = lex_decode_int(step_text, 1, MAX_STEPS, steps);
    if (status != Status::Ok) return failure(status);
    Photo snapshot;
    if (!jrn_rewind(journal, photo->photo_id, steps, snapshot)) {
        return failure(Status::Version);
    }
    reg_replace(registry, snapshot);
    return success({"OK ROLLBACK id=" + snapshot.photo_id +
                    " version=" + to_string(snapshot.version) +
                    " state=" + snapshot.state +
                    " score=" + to_string(snapshot.score) +
                    " mask_px=" + to_string(snapshot.mask_px)});
}

}  // namespace engine
