#include "common.hpp"
using namespace std;
using namespace engine;

OperationEngine::OperationEngine() {
    state_.initialized = false;
}

Frame OperationEngine::capture_frame() const {
    Frame frame;
    frame.state = state_;
    frame.rows = registry_.all_sorted();
    frame.next_id = registry_.next_id;
    return frame;
}

void OperationEngine::commit() {
    journal_.capture(capture_frame());
}

void OperationEngine::restore(const Frame& frame) {
    state_ = frame.state;
    registry_.items = frame.rows;
    registry_.next_id = frame.next_id;
}

vector<string> OperationEngine::initialize(int width, int shields) {
    state_ = GameState();
    state_.width = width;
    state_.ship_x = width / 2;
    state_.shields = shields;
    state_.initialized = true;
    registry_.reset();
    journal_.reset(capture_frame());
    ostringstream out;
    out << "OK INIT width=" << width << " shields=" << shields
        << " wave=1 tick=0";
    return {out.str()};
}

vector<string> OperationEngine::spawn(Kind kind, int x, int hp) {
    if (!state_.initialized) return {"ERR STATE"};
    if (x >= state_.width) return {"ERR RANGE"};
    if (registry_.count() >= 20) return {"ERR LIMIT"};
    Alien alien = build_alien(registry_.next_id, kind, x, hp);
    registry_.add(alien);
    commit();
    ostringstream out;
    out << "OK SPAWN id=" << alien.aid << " kind=" << kind_name(alien.kind)
        << " x=" << alien.x << " hp=" << alien.hp << " points=" << alien.points;
    return {out.str()};
}

vector<string> OperationEngine::move(int delta) {
    if (!state_.initialized) return {"ERR STATE"};
    const int target = state_.ship_x + delta;
    if (target < 0 || target >= state_.width) return {"ERR BOUNDS"};
    state_.ship_x = target;
    commit();
    return {"OK MOVE x=" + to_string(target)};
}

vector<string> OperationEngine::fire(int aid) {
    if (!state_.initialized) return {"ERR STATE"};
    Alien* alien = registry_.get(aid);
    if (alien == nullptr) return {"ERR NOT_FOUND"};
    if (!alien->alive) return {"ERR DEAD"};
    const bool destroyed = alien->damage(1);
    if (destroyed) state_.score += alien->points;
    commit();
    ostringstream out;
    out << "OK FIRE id=" << aid << " hp=" << alien->hp
        << " destroyed=" << (destroyed ? 1 : 0) << " score=" << state_.score;
    return {out.str()};
}

vector<string> OperationEngine::step(int count) {
    if (!state_.initialized) return {"ERR STATE"};
    for (int pass = 0; pass < count; ++pass) {
        ++state_.tick;
        for (Alien alien : registry_.alive_sorted()) {
            if (state_.tick % kind_speed(alien.kind) != 0) continue;
            const int direction = ((alien.aid + state_.tick) % 2 == 0) ? 1 : -1;
            int target = alien.x + direction;
            if (target < 0 || target >= state_.width) target = alien.x - direction;
            Alien* stored = registry_.get(alien.aid);
            if (stored != nullptr) stored->x = target;
        }
    }
    commit();
    ostringstream out;
    out << "OK STEP n=" << count << " tick=" << state_.tick
        << " alive=" << registry_.alive_count();
    return {out.str()};
}

vector<string> OperationEngine::rollback(int steps) {
    if (!state_.initialized) return {"ERR STATE"};
    Frame restored;
    if (!journal_.rollback(steps, restored)) return {"ERR EMPTY"};
    restore(restored);
    ostringstream out;
    out << "OK ROLLBACK steps=" << steps << " tick=" << state_.tick
        << " score=" << state_.score;
    return {out.str()};
}

vector<string> OperationEngine::report(const string& view, optional<string> kind, int limit) {
    if (!state_.initialized) return {"ERR STATE"};
    const vector<Alien> rows = registry_.all_sorted();
    if (view == "state") {
        return {state_header(state_, registry_.alive_count(), registry_.count())};
    }
    if (view == "roster") {
        const vector<Alien> chosen = filter_roster(rows, kind);
        vector<string> lines;
        for (const Alien& alien : chosen) lines.push_back(alien_line(alien));
        lines.push_back("END ROSTER count=" + to_string(chosen.size()));
        return lines;
    }
    if (view == "stats") {
        return {describe_stats(rows, registry_)};
    }
    if (view == "top") {
        vector<string> lines;
        const vector<Alien> best = top_aliens(rows, limit);
        int rank = 0;
        for (const Alien& alien : best) {
            ++rank;
            ostringstream out;
            out << "TOP rank=" << rank << " id=" << alien.aid
                << " points=" << alien.points << " kind=" << kind_name(alien.kind);
            lines.push_back(out.str());
        }
        lines.push_back("END TOP count=" + to_string(best.size()));
        return lines;
    }
    return {"ERR ARG"};
}
