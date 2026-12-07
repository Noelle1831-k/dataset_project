#include "common.hpp"

namespace engine {

i64 Registry::team_count() const {
    return static_cast<i64>(teams.size());
}

i64 Registry::contract_count() const {
    return static_cast<i64>(contracts.size());
}

void Registry::add_team(const Team &team) {
    if (teams.size() >= static_cast<std::size_t>(MAX_TEAMS)) {
        fail(Status::Policy);
    }
    if (teams.count(team.team_id) != 0) {
        fail(Status::Duplicate);
    }
    teams.emplace(team.team_id, team);
}

Team *Registry::find_team(const std::string &team_id) {
    const auto found = teams.find(team_id);
    return found == teams.end() ? nullptr : &found->second;
}

const Team *Registry::find_team(const std::string &team_id) const {
    const auto found = teams.find(team_id);
    return found == teams.end() ? nullptr : &found->second;
}

void Registry::add_contract(const Contract &contract) {
    Team *team = find_team(contract.team_id);
    if (team == nullptr) {
        fail(Status::NotFound);
    }
    if (contracts.count(contract.player_id) != 0) {
        fail(Status::Duplicate);
    }
    if (contracts.size() >= static_cast<std::size_t>(MAX_PLAYERS)) {
        fail(Status::Policy);
    }
    if (team->players >= MAX_PLAYERS_PER_TEAM) {
        fail(Status::Policy);
    }
    if (contract.salary > team->budget) {
        fail(Status::Policy);
    }
    apply_contract(*team, contract);
    contracts.emplace(contract.player_id, contract);
}

std::vector<Contract> Registry::contracts_for_team(const std::string &team_id) const {
    std::vector<Contract> rows;
    for (const auto &entry : contracts) {
        if (entry.second.team_id == team_id) {
            rows.push_back(entry.second);
        }
    }
    std::sort(rows.begin(), rows.end(),
              [](const Contract &left, const Contract &right) {
                  return left.player_id < right.player_id;
              });
    return rows;
}

Snapshot Registry::export_state() const {
    Snapshot snapshot;
    snapshot.teams.reserve(teams.size());
    snapshot.contracts.reserve(contracts.size());
    for (const auto &entry : teams) {
        snapshot.teams.push_back(entry.second);
    }
    for (const auto &entry : contracts) {
        snapshot.contracts.push_back(entry.second);
    }
    snapshot.matches = matches;
    snapshot.goals = goals;
    return snapshot;
}

void Registry::restore_state(const Snapshot &snapshot) {
    teams.clear();
    for (const Team &team : snapshot.teams) {
        teams.emplace(team.team_id, team);
    }
    contracts.clear();
    for (const Contract &contract : snapshot.contracts) {
        contracts.emplace(contract.player_id, contract);
    }
    matches = snapshot.matches;
    goals = snapshot.goals;
}

void Registry::record_match(i64 total_goals) {
    matches += 1;
    goals += total_goals;
}

}  // namespace engine
