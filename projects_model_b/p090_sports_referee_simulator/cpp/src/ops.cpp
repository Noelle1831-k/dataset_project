#include "common.hpp"

using namespace std;
using namespace engine;

OperationEngine::OperationEngine(Registry &registry, JournalLog &journal)
    : registry_(registry), journal_(journal) {}

bool OperationEngine::attached() const {
    return has_;
}

const Match &OperationEngine::match() const {
    return match_;
}

bool OperationEngine::init(const string &home, const string &away, const string &mode,
                           string &line, string &code) {
    if (has_) {
        code = "DUP";
        return false;
    }
    Match fresh;
    if (!dom_build(home, away, mode, fresh)) {
        code = "ARG";
        return false;
    }
    match_ = fresh;
    has_ = true;
    registry_.bind(match_);
    journal_.record("INIT", string(), &match_, 0);
    line = "OK INIT " + home + " " + away + " " + mode;
    return true;
}

bool OperationEngine::step(i64 count, string &line, string &code) {
    if (!has_) {
        code = "STATE";
        return false;
    }
    const i64 incidents = count * dom_mode_weight(match_.mode);
    journal_.push(match_.snapshot(), "STEP");
    const i64 baseTick = match_.tick;
    match_.tick = baseTick + count;
    for (i64 offset = 0; offset < incidents; ++offset) {
        const string &ident = ((baseTick + offset) % 2 == 0) ? match_.home : match_.away;
        Team *team = registry_.lookup(ident);
        if (team == NULL) {
            continue;
        }
        team->discipline += 20;
        dom_clamp(*team);
    }
    journal_.record("STEP", string(), &match_, incidents);
    line = "OK STEP " + jr_int(match_.tick) + " " + jr_int(incidents);
    return true;
}

bool OperationEngine::flag(const string &ident, const string &kind,
                           string &line, string &code) {
    if (!has_) {
        code = "STATE";
        return false;
    }
    Team *team = registry_.lookup(ident);
    if (team == NULL) {
        code = "NOTFOUND";
        return false;
    }
    journal_.push(match_.snapshot(), "FLAG");
    i64 penalty = 0;
    if (!dom_penalty(kind, match_.mode, penalty)) {
        code = "ARG";
        return false;
    }
    const i64 before = team->discipline;
    team->discipline += penalty;
    dom_clamp(*team);
    match_.flags += 1;
    i64 escalated = 0;
    if (kind == "FOUL") {
        team->fouls += 1;
        match_.fouls += 1;
    } else if (kind == "OFFSIDE") {
        team->offsides += 1;
    } else if (kind == "TIME") {
        team->times += 1;
    } else if (kind == "CARD") {
        team->cards += 1;
        match_.cards += 1;
        if (team->cards % kCardsThreshold == 0) {
            team->discipline += kCardEscalation;
            dom_clamp(*team);
            escalated = 1;
        }
    } else if (kind == "GOAL") {
        team->goals += 1;
        match_.goals += 1;
    }
    if (before < kAlertThreshold && team->discipline >= kAlertThreshold) {
        match_.alerts += 1;
        escalated = 1;
    }
    journal_.record("FLAG", ident, &match_, penalty);
    line = "OK FLAG " + ident + " " + kind + " disc=" + jr_int(team->discipline) +
           " cards=" + jr_int(team->cards) + " goals=" + jr_int(team->goals) +
           " esc=" + jr_int(escalated);
    return true;
}

bool OperationEngine::undo(string &line, string &code) {
    if (!has_) {
        code = "STATE";
        return false;
    }
    Snapshot snap;
    if (!journal_.pop(snap)) {
        code = "EMPTY";
        return false;
    }
    match_.restore(snap);
    journal_.record("UNDO", string(), &match_, 0);
    line = "OK UNDO " + jr_int(match_.tick);
    return true;
}

bool OperationEngine::state(string &line, string &code) const {
    if (!has_) {
        code = "STATE";
        return false;
    }
    const Team *home = registry_.lookup(match_.home);
    const Team *away = registry_.lookup(match_.away);
    if (home == NULL || away == NULL) {
        code = "STATE";
        return false;
    }
    line = "STATE tick=" + jr_int(match_.tick) + " mode=" + match_.mode + " " +
           match_.home + "=" + jr_int(home->goals) + "/" + jr_int(home->discipline) + " " +
           match_.away + "=" + jr_int(away->goals) + "/" + jr_int(away->discipline);
    return true;
}
