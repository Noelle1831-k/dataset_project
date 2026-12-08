#include "common.hpp"

namespace engine {

std::string status_code(Status status) {
    switch (status) {
    case Status::Ok:
        return "";
    case Status::BadArg:
        return "ARG";
    case Status::Range:
        return "RANGE";
    case Status::NotFound:
        return "NOT_FOUND";
    case Status::Empty:
        return "EMPTY";
    }
    return "ARG";
}

i64 Clip::length_ms() const {
    return end_ms - start_ms;
}

bool Clip::is_long() const {
    return length_ms() > kLongClipMs;
}

Status validate_fields(i64 start_ms, i64 end_ms, int priority, i64 score_bp) {
    if (start_ms < 0 || end_ms > kMaxPositionMs) {
        return Status::Range;
    }
    if (end_ms <= start_ms || end_ms - start_ms > kMaxClipMs) {
        return Status::Range;
    }
    if (priority < 0 || priority > kMaxPriority) {
        return Status::BadArg;
    }
    if (score_bp < 0 || score_bp > kMaxScoreBp) {
        return Status::BadArg;
    }
    return Status::Ok;
}

Status make_clip(const std::string &id, const std::string &source,
                 i64 start_ms, i64 end_ms, int priority, i64 score_bp,
                 Clip &out) {
    const Status status = validate_fields(start_ms, end_ms, priority, score_bp);
    if (status != Status::Ok) {
        return status;
    }
    out = Clip{id, source, start_ms, end_ms, priority, score_bp};
    return Status::Ok;
}

}  // namespace engine
