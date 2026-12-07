"use strict";

// Stateful league operations and policy validation.

const lexer = require("./lexer");
const domain = require("./domain");

function createOperationEngine(registry) {
  function register(params) {
    lexer.ensureKeys(params, ["id", "name", "budget", "rating"]);
    const teamId = lexer.requireIdent(params, "id", 8);
    const name = lexer.requireIdent(params, "name", 12);
    const budget = lexer.requireInt(params, "budget", 1000, 1000000);
    const rating = lexer.requireInt(params, "rating", 0, domain.MAX_RATING);
    const team = domain.createTeam(teamId, name, budget, rating);
    registry.addTeam(team);
    return `OK TEAM id=${teamId} name=${name} budget=${budget} rating=${rating}`;
  }

  function contract(params) {
    lexer.ensureKeys(params, ["team", "player", "salary", "impact"]);
    const teamId = lexer.requireIdent(params, "team", 8);
    const playerId = lexer.requireIdent(params, "player", 8);
    const salary = lexer.requireInt(params, "salary", 0, 100000);
    const impact = lexer.requireInt(params, "impact", 0, 100);
    const team = registry.getTeam(teamId);
    if (team === null) {
      lexer.fail("NOT_FOUND");
    }
    if (registry.listContracts().some((item) => item.playerId === playerId)) {
      lexer.fail("DUPLICATE");
    }
    if (team.players >= domain.MAX_PLAYERS_PER_TEAM) {
      lexer.fail("POLICY");
    }
    if (salary > team.budget) {
      lexer.fail("POLICY");
    }
    registry.addContract(domain.createContract(playerId, teamId, salary, impact));
    return `OK CONTRACT team=${teamId} player=${playerId} salary=${salary} impact=${impact} budget=${team.budget} rating=${team.rating}`;
  }

  function play(params) {
    lexer.ensureKeys(params, ["home", "away", "hg", "ag"]);
    const homeId = lexer.requireIdent(params, "home", 8);
    const awayId = lexer.requireIdent(params, "away", 8);
    const homeGoals = lexer.requireInt(params, "hg", 0, domain.MAX_GOALS);
    const awayGoals = lexer.requireInt(params, "ag", 0, domain.MAX_GOALS);
    if (homeId === awayId) {
      lexer.fail("POLICY");
    }
    const home = registry.getTeam(homeId);
    const away = registry.getTeam(awayId);
    if (home === null || away === null) {
      lexer.fail("NOT_FOUND");
    }
    if (registry.getMatches() >= domain.MAX_MATCHES) {
      lexer.fail("POLICY");
    }
    const result = domain.outcome(homeGoals, awayGoals);
    const incomes = domain.matchIncome(homeGoals, awayGoals, result);
    domain.recordScore(home, homeGoals, awayGoals);
    domain.recordScore(away, awayGoals, homeGoals);
    home.budget += incomes[0];
    away.budget += incomes[1];
    registry.recordMatch(homeGoals + awayGoals);
    return `OK MATCH home=${homeId} away=${awayId} hg=${homeGoals} ag=${awayGoals} result=${result} budget_home=${home.budget} budget_away=${away.budget}`;
  }

  return { register, contract, play };
}

module.exports = { createOperationEngine };
