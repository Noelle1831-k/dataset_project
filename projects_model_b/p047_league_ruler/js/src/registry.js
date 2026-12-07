"use strict";

// Indexed repository implemented as a module closure.

const { fail } = require("./lexer");
const domain = require("./domain");

function createRegistry() {
  const teams = new Map();
  const contracts = new Map();
  let matches = 0;
  let goals = 0;

  function teamCount() {
    return teams.size;
  }

  function contractCount() {
    return contracts.size;
  }

  function addTeam(team) {
    if (teams.size >= domain.MAX_TEAMS) {
      fail("POLICY");
    }
    if (teams.has(team.teamId)) {
      fail("DUPLICATE");
    }
    teams.set(team.teamId, team);
  }

  function getTeam(teamId) {
    const team = teams.get(teamId);
    return team === undefined ? null : team;
  }

  function addContract(contract) {
    const team = getTeam(contract.teamId);
    if (team === null) {
      fail("NOT_FOUND");
    }
    if (contracts.has(contract.playerId)) {
      fail("DUPLICATE");
    }
    if (contracts.size >= domain.MAX_PLAYERS) {
      fail("POLICY");
    }
    if (team.players >= domain.MAX_PLAYERS_PER_TEAM) {
      fail("POLICY");
    }
    if (contract.salary > team.budget) {
      fail("POLICY");
    }
    domain.applyContract(team, contract);
    contracts.set(contract.playerId, contract);
  }

  function listTeams() {
    return Array.from(teams.values());
  }

  function listContracts() {
    return Array.from(contracts.values());
  }

  function contractsForTeam(teamId) {
    return listContracts()
      .filter((contract) => contract.teamId === teamId)
      .sort((left, right) => (left.playerId < right.playerId ? -1 : 1));
  }

  function exportState() {
    return {
      teams: listTeams().map((team) => Object.assign({}, team)),
      contracts: listContracts().map((contract) => Object.assign({}, contract)),
      matches,
      goals,
    };
  }

  function restoreState(state) {
    teams.clear();
    contracts.clear();
    for (const team of state.teams) {
      teams.set(team.teamId, Object.assign({}, team));
    }
    for (const contract of state.contracts) {
      contracts.set(contract.playerId, Object.assign({}, contract));
    }
    matches = state.matches;
    goals = state.goals;
  }

  function recordMatch(totalGoals) {
    matches += 1;
    goals += totalGoals;
  }

  function getMatches() {
    return matches;
  }

  function getGoals() {
    return goals;
  }

  return {
    teamCount,
    contractCount,
    addTeam,
    getTeam,
    addContract,
    listTeams,
    listContracts,
    contractsForTeam,
    exportState,
    restoreState,
    recordMatch,
    getMatches,
    getGoals,
  };
}

module.exports = { createRegistry };
