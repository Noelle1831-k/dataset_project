#include "common.hpp"

namespace engine {

Event *Registry::find_event(const std::string &eid) {
    for (Event &ev : events) {
        if (ev.eid == eid) {
            return &ev;
        }
    }
    return nullptr;
}

Team *Registry::find_team(const std::string &eid, const std::string &tid) {
    for (Team &tm : teams) {
        if (tm.event == eid && tm.tid == tid) {
            return &tm;
        }
    }
    return nullptr;
}

Referee *Registry::find_ref(const std::string &eid, const std::string &rid) {
    for (Referee &rf : refs) {
        if (rf.event == eid && rf.rid == rid) {
            return &rf;
        }
    }
    return nullptr;
}

Fixture *Registry::find_fixture(const std::string &fid) {
    for (Fixture &fx : fixtures) {
        if (fx.fid == fid) {
            return &fx;
        }
    }
    return nullptr;
}

std::vector<Team *> Registry::teams_of(const std::string &eid) {
    std::vector<Team *> out;
    for (Team &tm : teams) {
        if (tm.event == eid) {
            out.push_back(&tm);
        }
    }
    return out;
}

std::vector<Referee *> Registry::refs_of(const std::string &eid) {
    std::vector<Referee *> out;
    for (Referee &rf : refs) {
        if (rf.event == eid) {
            out.push_back(&rf);
        }
    }
    return out;
}

std::vector<Fixture *> Registry::fixtures_of(const std::string &eid) {
    std::vector<Fixture *> out;
    for (Fixture &fx : fixtures) {
        if (fx.event == eid) {
            out.push_back(&fx);
        }
    }
    return out;
}

i64 Registry::final_count(const std::string &eid) {
    i64 count = 0;
    for (const Fixture &fx : fixtures) {
        if (fx.event == eid && fx.status == FIX_FINAL) {
            count += 1;
        }
    }
    return count;
}

i64 Registry::goals_of(const std::string &eid) {
    i64 total = 0;
    for (const Fixture &fx : fixtures) {
        if (fx.event == eid && fx.status == FIX_FINAL) {
            total += fx.home_score + fx.away_score;
        }
    }
    return total;
}

Snapshot Registry::snapshot() const {
    Snapshot snap;
    snap.events = events;
    snap.teams = teams;
    snap.refs = refs;
    snap.fixtures = fixtures;
    return snap;
}

void Registry::restore(const Snapshot &snap) {
    events = snap.events;
    teams = snap.teams;
    refs = snap.refs;
    fixtures = snap.fixtures;
}

}  // namespace engine
