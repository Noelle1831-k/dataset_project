#include "app.hpp"

Team::Team()
    : sport(""), w(0), d(0), l(0), gf(0), ga(0) {
}

Fixture::Fixture()
    : home(""), away(""), sport(""), seq(0), has_pred(false), ph(0), pd(0), pa(0),
      pick(""), evaluated(false), actual(""), skill(0) {
}

Store::Store()
    : seq(0) {
}

Team make_team(const std::string &sport, long long wins, long long draws, long long losses, long long gf, long long ga) {
    Team team;
    team.sport = sport;
    team.w = wins;
    team.d = draws;
    team.l = losses;
    team.gf = gf;
    team.ga = ga;
    return team;
}

Fixture make_fixture(const std::string &home, const std::string &away, const std::string &sport, long long seq) {
    Fixture fixture;
    fixture.home = home;
    fixture.away = away;
    fixture.sport = sport;
    fixture.seq = seq;
    return fixture;
}

bool team_exists(const Store &store, const std::string &tid) {
    return store.teams.find(tid) != store.teams.end();
}

bool fixture_exists(const Store &store, const std::string &fid) {
    return store.fixtures.find(fid) != store.fixtures.end();
}

std::vector<std::string> team_ids(const Store &store) {
    std::vector<std::string> ids;
    std::map<std::string, Team>::const_iterator it = store.teams.begin();
    while (it != store.teams.end()) {
        ids.push_back(it->first);
        ++it;
    }
    return ids;
}

std::vector<std::string> fixture_ids_sorted(const Store &store) {
    std::vector<std::pair<long long, std::string> > order;
    std::map<std::string, Fixture>::const_iterator it = store.fixtures.begin();
    while (it != store.fixtures.end()) {
        order.push_back(std::make_pair(it->second.seq, it->first));
        ++it;
    }
    std::sort(order.begin(), order.end());
    std::vector<std::string> ids;
    for (std::size_t i = 0; i < order.size(); i += 1) {
        ids.push_back(order[i].second);
    }
    return ids;
}

long long fixture_count(const Store &store) {
    return static_cast<long long>(store.fixtures.size());
}

Team snapshot_team(const Store &store, const std::string &tid) {
    std::map<std::string, Team>::const_iterator it = store.teams.find(tid);
    if (it == store.teams.end()) {
        return Team();
    }
    return it->second;
}

void clear_prediction(Store &store, const std::string &fid) {
    std::map<std::string, Fixture>::iterator it = store.fixtures.find(fid);
    if (it == store.fixtures.end()) {
        return;
    }
    it->second.has_pred = false;
    it->second.ph = 0;
    it->second.pd = 0;
    it->second.pa = 0;
    it->second.pick = "";
}

void clear_evaluation(Store &store, const std::string &fid) {
    std::map<std::string, Fixture>::iterator it = store.fixtures.find(fid);
    if (it == store.fixtures.end()) {
        return;
    }
    it->second.evaluated = false;
    it->second.actual = "";
    it->second.skill = 0;
}
