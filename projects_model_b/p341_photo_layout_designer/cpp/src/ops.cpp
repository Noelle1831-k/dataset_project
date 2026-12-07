#include "common.hpp"

using namespace std;
using namespace engine;

namespace engine {

Outcome fail(const string &code) {
    Outcome outcome;
    outcome.ok = false;
    outcome.lines.push_back("ERR " + code);
    return outcome;
}

Outcome succeed(const vector<string> &lines) {
    Outcome outcome;
    outcome.ok = true;
    outcome.lines = lines;
    return outcome;
}

void Engine::snapshot(Layout &layout, const string &kind) {
    log_.record(layout.ident, kind, snapshot_frames(layout));
}

Layout *Engine::require_layout(const string &ident, Outcome &bad) {
    Layout *layout = reg_.get(ident);
    if (layout == nullptr) {
        bad = fail("LAYOUT_NOT_FOUND");
        return nullptr;
    }
    return layout;
}

Frame *Engine::require_frame(Layout &layout, const string &photo, Outcome &bad) {
    Frame *frame = reg_.find_frame(layout, photo);
    if (frame == nullptr) {
        bad = fail("FRAME_NOT_FOUND");
        return nullptr;
    }
    return frame;
}

Outcome Engine::cmd_layout(const vector<string> &args) {
    if (args.size() != 3) {
        return fail("ARGS");
    }
    vector<string> ids;
    vector<i64> nums;
    LexCode code = decode_operands(args, 1, ids, nums,
                                   {Range{limits::canvas_min, limits::canvas_max},
                                    Range{limits::canvas_min, limits::canvas_max}});
    if (code != LexCode::Ok) {
        return fail(lex_name(code));
    }
    int width = static_cast<int>(nums[0]);
    int height = static_cast<int>(nums[1]);
    if (reg_.create(ids[0], width, height) == nullptr) {
        return fail("LAYOUT_EXISTS");
    }
    log_.forget(ids[0]);
    ostringstream out;
    out << "OK LAYOUT " << ids[0] << " canvas=" << width << "x" << height;
    return succeed({out.str()});
}

Outcome Engine::cmd_place(const vector<string> &args) {
    if (args.size() != 6) {
        return fail("ARGS");
    }
    vector<string> ids;
    vector<i64> nums;
    LexCode code = decode_operands(args, 2, ids, nums,
                                   {Range{limits::coord_min, limits::coord_max},
                                    Range{limits::coord_min, limits::coord_max},
                                    Range{limits::frame_min, limits::frame_max},
                                    Range{limits::frame_min, limits::frame_max}});
    if (code != LexCode::Ok) {
        return fail(lex_name(code));
    }
    Outcome bad;
    Layout *layout = require_layout(ids[0], bad);
    if (layout == nullptr) {
        return bad;
    }
    if (reg_.has_frame(*layout, ids[1])) {
        return fail("DUPLICATE");
    }
    int x = static_cast<int>(nums[0]);
    int y = static_cast<int>(nums[1]);
    int w = static_cast<int>(nums[2]);
    int h = static_cast<int>(nums[3]);
    if (!frame_fits(*layout, x, y, w, h)) {
        return fail("BOUNDS");
    }
    int slot = first_free_zorder(*layout);
    if (slot < 0) {
        return fail("ZORDER");
    }
    Frame frame = build_frame(ids[1], x, y, w, h, 0, slot);
    snapshot(*layout, "PLACE");
    reg_.put(*layout, frame);
    reg_.touch();
    ostringstream out;
    out << "OK PLACE " << ids[0] << " " << ids[1] << " x=" << x << " y=" << y
        << " w=" << w << " h=" << h << " border=0 z=" << slot << " area=" << frame.area();
    return succeed({out.str()});
}

Outcome Engine::cmd_move(const vector<string> &args) {
    if (args.size() != 4) {
        return fail("ARGS");
    }
    vector<string> ids;
    vector<i64> nums;
    LexCode code = decode_operands(args, 2, ids, nums,
                                   {Range{limits::coord_min, limits::coord_max},
                                    Range{limits::coord_min, limits::coord_max}});
    if (code != LexCode::Ok) {
        return fail(lex_name(code));
    }
    Outcome bad;
    Layout *layout = require_layout(ids[0], bad);
    if (layout == nullptr) {
        return bad;
    }
    Frame *frame = require_frame(*layout, ids[1], bad);
    if (frame == nullptr) {
        return bad;
    }
    int x = static_cast<int>(nums[0]);
    int y = static_cast<int>(nums[1]);
    if (!frame_fits(*layout, x, y, frame->w, frame->h)) {
        return fail("BOUNDS");
    }
    Frame moved = build_frame(ids[1], x, y, frame->w, frame->h, frame->border, frame->zorder);
    snapshot(*layout, "MOVE");
    reg_.put(*layout, moved);
    reg_.touch();
    ostringstream out;
    out << "OK MOVE " << ids[0] << " " << ids[1] << " x=" << x << " y=" << y;
    return succeed({out.str()});
}

Outcome Engine::cmd_style(const vector<string> &args) {
    if (args.size() != 4) {
        return fail("ARGS");
    }
    vector<string> ids;
    vector<i64> nums;
    LexCode code = decode_operands(args, 2, ids, nums,
                                   {Range{0, limits::border_max},
                                    Range{limits::zorder_min, limits::zorder_max}});
    if (code != LexCode::Ok) {
        return fail(lex_name(code));
    }
    Outcome bad;
    Layout *layout = require_layout(ids[0], bad);
    if (layout == nullptr) {
        return bad;
    }
    Frame *frame = require_frame(*layout, ids[1], bad);
    if (frame == nullptr) {
        return bad;
    }
    int border = static_cast<int>(nums[0]);
    int zorder = static_cast<int>(nums[1]);
    if (!zorder_free(*layout, zorder, ids[1])) {
        return fail("ZORDER");
    }
    Frame styled = build_frame(ids[1], frame->x, frame->y, frame->w, frame->h, border, zorder);
    snapshot(*layout, "STYLE");
    reg_.put(*layout, styled);
    reg_.touch();
    ostringstream out;
    out << "OK STYLE " << ids[0] << " " << ids[1] << " border=" << border << " z=" << zorder;
    return succeed({out.str()});
}

Outcome Engine::cmd_remove(const vector<string> &args) {
    if (args.size() != 2) {
        return fail("ARGS");
    }
    vector<string> ids;
    vector<i64> nums;
    LexCode code = decode_operands(args, 2, ids, nums, {});
    if (code != LexCode::Ok) {
        return fail(lex_name(code));
    }
    Outcome bad;
    Layout *layout = require_layout(ids[0], bad);
    if (layout == nullptr) {
        return bad;
    }
    if (require_frame(*layout, ids[1], bad) == nullptr) {
        return bad;
    }
    snapshot(*layout, "REMOVE");
    reg_.drop(*layout, ids[1]);
    reg_.touch();
    ostringstream out;
    out << "OK REMOVE " << ids[0] << " " << ids[1]
        << " frames=" << reg_.frame_count(*layout);
    return succeed({out.str()});
}

Outcome Engine::cmd_rollback(const vector<string> &args) {
    if (args.size() != 1) {
        return fail("ARGS");
    }
    vector<string> ids;
    vector<i64> nums;
    LexCode code = decode_operands(args, 1, ids, nums, {});
    if (code != LexCode::Ok) {
        return fail(lex_name(code));
    }
    Outcome bad;
    Layout *layout = require_layout(ids[0], bad);
    if (layout == nullptr) {
        return bad;
    }
    Snapshot snap;
    if (!log_.undo(ids[0], snap)) {
        return fail("ROLLBACK_EMPTY");
    }
    layout->frames = std::move(snap.frames);
    reg_.touch();
    ostringstream out;
    out << "OK ROLLBACK " << ids[0] << " frames=" << reg_.frame_count(*layout)
        << " action=" << snap.kind;
    return succeed({out.str()});
}

Outcome Engine::cmd_inspect(const vector<string> &args) {
    if (args.size() != 2) {
        return fail("ARGS");
    }
    vector<string> ids;
    vector<i64> nums;
    LexCode code = decode_operands(args, 2, ids, nums, {});
    if (code != LexCode::Ok) {
        return fail(lex_name(code));
    }
    Outcome bad;
    Layout *layout = require_layout(ids[0], bad);
    if (layout == nullptr) {
        return bad;
    }
    Frame *frame = require_frame(*layout, ids[1], bad);
    if (frame == nullptr) {
        return bad;
    }
    return succeed({format_frame(ids[0], *frame)});
}

Outcome Engine::cmd_fit(const vector<string> &args) {
    if (args.size() != 2) {
        return fail("ARGS");
    }
    vector<string> ids;
    vector<i64> nums;
    LexCode code = decode_operands(args, 1, ids, nums, {Range{0, limits::rank_max}});
    if (code != LexCode::Ok) {
        return fail(lex_name(code));
    }
    Outcome bad;
    Layout *layout = require_layout(ids[0], bad);
    if (layout == nullptr) {
        return bad;
    }
    vector<string> lines;
    lines.push_back(format_fit(*layout));
    vector<Frame> ranked = rank_frames(collect_frames(*layout), static_cast<int>(nums[0]));
    for (size_t i = 0; i < ranked.size(); ++i) {
        lines.push_back(format_rank(static_cast<int>(i) + 1, ranked[i]));
    }
    return succeed(lines);
}

Outcome Engine::cmd_report(const vector<string> &args) {
    if (args.size() != 1) {
        return fail("ARGS");
    }
    vector<string> ids;
    vector<i64> nums;
    LexCode code = decode_operands(args, 1, ids, nums, {});
    if (code != LexCode::Ok) {
        return fail(lex_name(code));
    }
    Outcome bad;
    Layout *layout = require_layout(ids[0], bad);
    if (layout == nullptr) {
        return bad;
    }
    vector<Frame> frames = collect_frames(*layout);
    int bordered = count_bordered(frames);
    Frame *hero = largest_frame(frames);
    return succeed({format_report(*layout, bordered, hero)});
}

Outcome Engine::handle(const string &verb, const vector<string> &args) {
    if (verb == "EXIT" || verb == "QUIT") {
        Outcome outcome;
        outcome.stop = true;
        return outcome;
    }
    if (verb == "LAYOUT") {
        return cmd_layout(args);
    }
    if (verb == "PLACE") {
        return cmd_place(args);
    }
    if (verb == "MOVE") {
        return cmd_move(args);
    }
    if (verb == "STYLE") {
        return cmd_style(args);
    }
    if (verb == "REMOVE") {
        return cmd_remove(args);
    }
    if (verb == "ROLLBACK") {
        return cmd_rollback(args);
    }
    if (verb == "INSPECT") {
        return cmd_inspect(args);
    }
    if (verb == "FIT") {
        return cmd_fit(args);
    }
    if (verb == "REPORT") {
        return cmd_report(args);
    }
    return fail("SYNTAX");
}

}  // namespace engine
