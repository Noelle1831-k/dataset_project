#include "app.hpp"

#include <utility>

static std::string parse_frame_args(const std::vector<std::string> &tokens,
                                    Frame &frame) {
    if (!count_args(tokens, 7)) {
        return "SYNTAX";
    }
    if (!valid_id(tokens[1])) {
        return "ARG";
    }
    int x = 0;
    int y = 0;
    int w = 0;
    int h = 0;
    int lum = 0;
    if (!parse_bounded(tokens[2], -COORD_LIMIT, COORD_LIMIT, x)) {
        return "ARG";
    }
    if (!parse_bounded(tokens[3], -COORD_LIMIT, COORD_LIMIT, y)) {
        return "ARG";
    }
    if (!parse_bounded(tokens[4], 1, 100000, w)) {
        return "ARG";
    }
    if (!parse_bounded(tokens[5], 1, 100000, h)) {
        return "ARG";
    }
    if (!parse_bounded(tokens[6], 0, LUM_LIMIT, lum)) {
        return "ARG";
    }
    frame.fid = tokens[1];
    frame.x = x;
    frame.y = y;
    frame.w = w;
    frame.h = h;
    frame.lum = lum;
    return "";
}

std::string apply_add(Store &store, History &history,
                      const std::vector<std::string> &tokens) {
    Frame frame;
    std::string error = parse_frame_args(tokens, frame);
    if (!error.empty()) {
        return error;
    }
    if (store.find(frame.fid) != nullptr) {
        return "DUP_ID";
    }
    if (store.is_full()) {
        return "FULL";
    }
    history.begin();
    store.insert(frame);
    history.record_add(frame.fid);
    return "";
}

std::string apply_move(Store &store, History &history,
                       const std::vector<std::string> &tokens) {
    if (!count_args(tokens, 4)) {
        return "SYNTAX";
    }
    if (!valid_id(tokens[1])) {
        return "ARG";
    }
    int dx = 0;
    int dy = 0;
    if (!parse_bounded(tokens[2], -COORD_LIMIT, COORD_LIMIT, dx)) {
        return "ARG";
    }
    if (!parse_bounded(tokens[3], -COORD_LIMIT, COORD_LIMIT, dy)) {
        return "ARG";
    }
    Frame *frame = store.find(tokens[1]);
    if (frame == nullptr) {
        return "NO_ID";
    }
    int next_x = frame->x + dx;
    int next_y = frame->y + dy;
    if (next_x < -COORD_LIMIT || next_x > COORD_LIMIT) {
        return "RANGE";
    }
    if (next_y < -COORD_LIMIT || next_y > COORD_LIMIT) {
        return "RANGE";
    }
    history.begin();
    history.record_move(frame->fid, frame->x, frame->y);
    frame->x = next_x;
    frame->y = next_y;
    return "";
}

std::string apply_expose(Store &store, History &history,
                         const std::vector<std::string> &tokens) {
    if (!count_args(tokens, 3)) {
        return "SYNTAX";
    }
    if (!valid_id(tokens[1])) {
        return "ARG";
    }
    int delta = 0;
    if (!parse_bounded(tokens[2], -LUM_LIMIT, LUM_LIMIT, delta)) {
        return "ARG";
    }
    Frame *frame = store.find(tokens[1]);
    if (frame == nullptr) {
        return "NO_ID";
    }
    int next_lum = frame->lum + delta;
    if (next_lum < 0) {
        next_lum = 0;
    } else if (next_lum > LUM_LIMIT) {
        next_lum = LUM_LIMIT;
    }
    if (next_lum != frame->lum) {
        history.begin();
        history.record_lum(frame->fid, frame->lum);
        frame->lum = next_lum;
    }
    return "";
}

AlignResult align_frames(Store &store, History &history, int tolerance) {
    std::vector<Frame *> ordered = order_for_align(store);
    AlignResult result = {0, 0, 0, 0};
    if (ordered.empty()) {
        return result;
    }
    std::vector<std::pair<Frame *, int> > plan;
    int seams = 0;
    int cursor = ordered[0]->x + ordered[0]->w;
    std::size_t index = 1;
    while (index < ordered.size()) {
        Frame *frame = ordered[index];
        int gap = frame->x - cursor;
        int target = frame->x;
        if (gap < 0) {
            target = cursor;
            plan.push_back(std::make_pair(frame, target));
        } else if (gap > tolerance) {
            ++seams;
        }
        cursor = target + frame->w;
        ++index;
    }
    int total_shift = 0;
    if (!plan.empty()) {
        history.begin();
        for (std::size_t pos = 0; pos < plan.size(); ++pos) {
            Frame *frame = plan[pos].first;
            int target = plan[pos].second;
            total_shift += target - frame->x;
            history.record_move(frame->fid, frame->x, frame->y);
            frame->x = target;
        }
    }
    result.shifted = static_cast<int>(plan.size());
    result.total_shift = total_shift;
    result.seams = seams;
    result.span = store.span_width();
    return result;
}
