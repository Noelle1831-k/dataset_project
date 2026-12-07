#include "common.hpp"

using namespace std;
using namespace engine;

namespace {

enum class Arg { Ok, Missing, Bad };

Arg take_int(const Pairs &pairs, const string &key, i64 &out) {
    const string *raw = lookup(pairs, key);
    if (raw == nullptr) {
        return Arg::Missing;
    }
    if (!decode_int(*raw, out)) {
        return Arg::Bad;
    }
    return Arg::Ok;
}

Outcome fail(Status st) {
    Outcome outcome;
    outcome.status = st;
    return outcome;
}

Outcome pass(const string &line) {
    Outcome outcome;
    outcome.status = Status::Ok;
    outcome.line = line;
    return outcome;
}

bool at_cell(const Registry &reg, int x, int y, int cx, int cy) {
    return x == cx && y == cy;
}

}  // namespace

Outcome engine::op_init(Registry &reg, const Pairs &pairs) {
    if (reject_unknown(pairs, {"size", "start", "goal"})) {
        return fail(Status::BadArg);
    }
    const string *raw_size = lookup(pairs, "size");
    if (raw_size == nullptr) {
        return fail(Status::Missing);
    }
    i64 size = 0;
    if (!decode_int(*raw_size, size)) {
        return fail(Status::BadType);
    }
    const string *raw_start = lookup(pairs, "start");
    const string *raw_goal = lookup(pairs, "goal");
    if (raw_start == nullptr || raw_goal == nullptr) {
        return fail(Status::Missing);
    }
    int ax = 0, ay = 0, bx = 0, by = 0;
    if (!decode_cell(*raw_start, ax, ay) || !decode_cell(*raw_goal, bx, by)) {
        return fail(Status::BadType);
    }
    if (size < MIN_SIZE || size > MAX_SIZE) {
        return fail(Status::Range);
    }
    if (ax == bx && ay == by) {
        return fail(Status::BadCell);
    }
    if (!valid_cell(static_cast<int>(size), ax, ay) || !valid_cell(static_cast<int>(size), bx, by)) {
        return fail(Status::Range);
    }
    reg.reset(static_cast<int>(size), ax, ay, bx, by);
    char buf[192];
    std::snprintf(buf, sizeof(buf), "INIT size=%lld start=%d,%d goal=%d,%d",
                  static_cast<long long>(size), ax, ay, bx, by);
    return pass(string(buf));
}

Outcome engine::op_wall(Registry &reg, const Pairs &pairs) {
    if (!reg.active) {
        return fail(Status::NoLevel);
    }
    if (reject_unknown(pairs, {"x", "y"})) {
        return fail(Status::BadArg);
    }
    i64 x = 0;
    i64 y = 0;
    Arg state = take_int(pairs, "x", x);
    if (state != Arg::Ok) {
        return fail(state == Arg::Missing ? Status::Missing : Status::BadType);
    }
    state = take_int(pairs, "y", y);
    if (state != Arg::Ok) {
        return fail(state == Arg::Missing ? Status::Missing : Status::BadType);
    }
    if (!reg.in_bounds(static_cast<int>(x), static_cast<int>(y))) {
        return fail(Status::Range);
    }
    if (at_cell(reg, static_cast<int>(x), static_cast<int>(y), reg.sx, reg.sy) ||
        at_cell(reg, static_cast<int>(x), static_cast<int>(y), reg.gx, reg.gy)) {
        return fail(Status::BadCell);
    }
    if (reg.arrow_at(static_cast<int>(x), static_cast<int>(y)) != nullptr) {
        return fail(Status::Occupied);
    }
    bool on = reg.toggle_wall(static_cast<int>(x), static_cast<int>(y));
    char buf[160];
    std::snprintf(buf, sizeof(buf), "WALL x=%d y=%d on=%d count=%d", static_cast<int>(x),
                  static_cast<int>(y), on ? 1 : 0, reg.wall_count());
    return pass(string(buf));
}

Outcome engine::op_place(Registry &reg, const Pairs &pairs) {
    if (!reg.active) {
        return fail(Status::NoLevel);
    }
    if (reject_unknown(pairs, {"id", "x", "y", "dir"})) {
        return fail(Status::BadArg);
    }
    for (const string &key : {"id", "x", "y", "dir"}) {
        if (lookup(pairs, key) == nullptr) {
            return fail(Status::Missing);
        }
    }
    string ident;
    if (!decode_ident(*lookup(pairs, "id"), ident)) {
        return fail(Status::BadId);
    }
    i64 x = 0;
    i64 y = 0;
    if (take_int(pairs, "x", x) != Arg::Ok || take_int(pairs, "y", y) != Arg::Ok) {
        return fail(Status::BadType);
    }
    int dir = dir_index(*lookup(pairs, "dir"));
    if (dir < 0) {
        return fail(Status::BadArg);
    }
    if (reg.arrows.find(ident) != reg.arrows.end()) {
        return fail(Status::DupId);
    }
    if (!reg.in_bounds(static_cast<int>(x), static_cast<int>(y))) {
        return fail(Status::Range);
    }
    if (reg.has_wall(static_cast<int>(x), static_cast<int>(y)) ||
        reg.arrow_at(static_cast<int>(x), static_cast<int>(y)) != nullptr) {
        return fail(Status::Occupied);
    }
    Arrow arrow;
    arrow.ident = ident;
    arrow.x = static_cast<int>(x);
    arrow.y = static_cast<int>(y);
    arrow.dir = dir;
    if (!reg.add_arrow(arrow)) {
        return fail(Status::Full);
    }
    char buf[192];
    std::snprintf(buf, sizeof(buf), "PLACE id=%s x=%d y=%d dir=%s count=%d", ident.c_str(),
                  arrow.x, arrow.y, dir_name(dir).c_str(), reg.arrow_count());
    return pass(string(buf));
}

Outcome engine::op_remove(Registry &reg, const Pairs &pairs) {
    if (!reg.active) {
        return fail(Status::NoLevel);
    }
    if (reject_unknown(pairs, {"id"})) {
        return fail(Status::BadArg);
    }
    const string *raw = lookup(pairs, "id");
    if (raw == nullptr) {
        return fail(Status::Missing);
    }
    string ident;
    if (!decode_ident(*raw, ident)) {
        return fail(Status::BadId);
    }
    if (reg.arrows.find(ident) == reg.arrows.end()) {
        return fail(Status::NotFound);
    }
    reg.remove_arrow(ident);
    char buf[128];
    std::snprintf(buf, sizeof(buf), "REMOVE id=%s count=%d", ident.c_str(), reg.arrow_count());
    return pass(string(buf));
}

Outcome engine::op_rotate(Registry &reg, const Pairs &pairs) {
    if (!reg.active) {
        return fail(Status::NoLevel);
    }
    if (reject_unknown(pairs, {"id", "steps"})) {
        return fail(Status::BadArg);
    }
    const string *raw = lookup(pairs, "id");
    if (raw == nullptr) {
        return fail(Status::Missing);
    }
    string ident;
    if (!decode_ident(*raw, ident)) {
        return fail(Status::BadId);
    }
    i64 steps = 1;
    Arg state = take_int(pairs, "steps", steps);
    if (state == Arg::Bad) {
        return fail(Status::BadType);
    }
    if (steps < 0 || steps > 999) {
        return fail(Status::Range);
    }
    auto found = reg.arrows.find(ident);
    if (found == reg.arrows.end()) {
        return fail(Status::NotFound);
    }
    found->second.dir = rotate_index(found->second.dir, static_cast<int>(steps));
    char buf[128];
    std::snprintf(buf, sizeof(buf), "ROTATE id=%s dir=%s steps=%d", ident.c_str(),
                  dir_name(found->second.dir).c_str(), static_cast<int>(steps % 4));
    return pass(string(buf));
}

Outcome engine::op_step(Registry &reg, const Pairs &pairs) {
    if (!reg.active) {
        return fail(Status::NoLevel);
    }
    if (reject_unknown(pairs, {"n"})) {
        return fail(Status::BadArg);
    }
    i64 count = 1;
    Arg state = take_int(pairs, "n", count);
    if (state == Arg::Bad) {
        return fail(Status::BadType);
    }
    if (count < 1 || count > 999) {
        return fail(Status::Range);
    }
    if (reg.phase != Run::Running) {
        return fail(Status::StateErr);
    }
    int moved = 0;
    while (moved < count && reg.phase == Run::Running) {
        const Arrow *arrow = reg.arrow_at(reg.px, reg.py);
        if (arrow == nullptr) {
            reg.phase = Run::Stuck;
            break;
        }
        int nx = reg.px + DX[arrow->dir];
        int ny = reg.py + DY[arrow->dir];
        if (!reg.in_bounds(nx, ny) || reg.has_wall(nx, ny)) {
            reg.phase = Run::Stuck;
            break;
        }
        reg.px = nx;
        reg.py = ny;
        reg.ticks += 1;
        moved += 1;
        if (reg.px == reg.gx && reg.py == reg.gy) {
            reg.phase = Run::Complete;
            break;
        }
    }
    reg.steps += 1;
    char buf[160];
    std::snprintf(buf, sizeof(buf), "STEP ticks=%lld pos=%d,%d status=%s",
                  static_cast<long long>(reg.ticks), reg.px, reg.py, run_name(reg.phase).c_str());
    return pass(string(buf));
}

Outcome engine::op_undo(Registry &reg, Journal &journal, const Pairs &pairs) {
    if (reject_unknown(pairs, {"n"})) {
        return fail(Status::BadArg);
    }
    i64 count = 1;
    Arg state = take_int(pairs, "n", count);
    if (state == Arg::Bad) {
        return fail(Status::BadType);
    }
    if (count < 1 || count > 999) {
        return fail(Status::Range);
    }
    if (journal.depth() == 0) {
        return fail(Status::Empty);
    }
    Snapshot restored;
    int taken = journal.replay(static_cast<int>(count), restored);
    reg.restore(restored);
    char buf[192];
    std::snprintf(buf, sizeof(buf), "UNDO n=%d depth=%d status=%s pos=%d,%d ticks=%lld",
                  taken, journal.depth(), run_name(reg.phase).c_str(), reg.px, reg.py,
                  static_cast<long long>(reg.ticks));
    return pass(string(buf));
}
