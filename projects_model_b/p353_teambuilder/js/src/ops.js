"use strict";

const {
  decodeChoice, decodeIdent, decodeInt, ensureKeys,
} = require("./lexer");
const {
  DRILLS, ROLES, TRAIN_COST, domainError, applyDrill, makeAthlete,
  makeTeam, teamPower, totalSkill, totalStamina,
} = require("./domain");

function createOperationEngine(registry, journal) {
  function register(args) {
    ensureKeys(args, ["team", "name", "budget"]);
    const teamId = decodeIdent(args, "team", { required: true });
    const name = decodeIdent(args, "name", { required: true });
    const budget = decodeInt(args, "budget", { required: true, low: 0, high: 1000000 });
    if (registry.team(teamId) !== null) {
      throw domainError("CONFLICT");
    }
    journal.record(registry);
    registry.addTeam(makeTeam(teamId, name, budget));
    return [`OK REGISTERED team=${teamId} name=${name} budget=${budget}`];
  }

  function recruit(args) {
    ensureKeys(args, ["team", "athlete", "role", "skill", "stamina", "salary"]);
    const teamId = decodeIdent(args, "team", { required: true });
    const athleteId = decodeIdent(args, "athlete", { required: true });
    const role = decodeChoice(args, "role", ROLES);
    const skill = decodeInt(args, "skill", { required: true, low: 0, high: 100 });
    const stamina = decodeInt(args, "stamina", { required: true, low: 0, high: 100 });
    const salary = decodeInt(args, "salary", { required: true, low: 0, high: 100000 });
    const team = registry.team(teamId);
    if (team === null) {
      throw domainError("NOT_FOUND");
    }
    if (registry.athlete(athleteId) !== null) {
      throw domainError("CONFLICT");
    }
    if (team.budget < salary) {
      throw domainError("BUDGET");
    }
    journal.record(registry);
    team.budget -= salary;
    registry.addAthlete(makeAthlete(athleteId, teamId, role, skill, stamina, salary));
    return [`OK RECRUITED athlete=${athleteId} team=${teamId} role=${role} ` +
      `skill=${skill} stamina=${stamina} salary=${salary}`];
  }

  function train(args) {
    ensureKeys(args, ["team", "athlete", "drill"]);
    const teamId = decodeIdent(args, "team", { required: true });
    const athleteId = decodeIdent(args, "athlete", { required: true });
    const drill = decodeChoice(args, "drill", DRILLS);
    const team = registry.team(teamId);
    const athlete = registry.athlete(athleteId);
    if (team === null || athlete === null || athlete.team !== teamId) {
      throw domainError("NOT_FOUND");
    }
    if (team.budget < TRAIN_COST) {
      throw domainError("BUDGET");
    }
    const next = applyDrill(athlete, drill);
    journal.record(registry);
    athlete.skill = next.skill;
    athlete.stamina = next.stamina;
    team.budget -= TRAIN_COST;
    return [`OK TRAINED athlete=${athleteId} skill=${next.skill} ` +
      `stamina=${next.stamina} budget=${team.budget}`];
  }

  function chooseWinner(homeId, awayId, homeScore, awayScore, homeRoster, awayRoster) {
    if (homeScore !== awayScore) {
      return homeScore > awayScore ? homeId : awayId;
    }
    const homeStamina = totalStamina(homeRoster);
    const awayStamina = totalStamina(awayRoster);
    if (homeStamina !== awayStamina) {
      return homeStamina > awayStamina ? homeId : awayId;
    }
    const homeSkill = totalSkill(homeRoster);
    const awaySkill = totalSkill(awayRoster);
    if (homeSkill !== awaySkill) {
      return homeSkill > awaySkill ? homeId : awayId;
    }
    return homeId < awayId ? homeId : awayId;
  }

  function match(args) {
    ensureKeys(args, ["home", "away"]);
    const homeId = decodeIdent(args, "home", { required: true });
    const awayId = decodeIdent(args, "away", { required: true });
    if (homeId === awayId) {
      throw domainError("ARG");
    }
    const home = registry.team(homeId);
    const away = registry.team(awayId);
    if (home === null || away === null) {
      throw domainError("NOT_FOUND");
    }
    const homeRoster = registry.roster(home);
    const awayRoster = registry.roster(away);
    if (homeRoster.length < 3 || awayRoster.length < 3) {
      throw domainError("EMPTY");
    }
    journal.record(registry);
    const homePower = teamPower(home, homeRoster);
    const awayPower = teamPower(away, awayRoster);
    const homeScore = 5 + Math.floor(homePower / 10);
    const awayScore = Math.floor(awayPower / 10);
    const winner = chooseWinner(homeId, awayId, homeScore, awayScore,
      homeRoster, awayRoster);
    if (winner === homeId) {
      home.wins += 1;
      away.losses += 1;
    } else {
      away.wins += 1;
      home.losses += 1;
    }
    return [`OK MATCH home=${homeId} away=${awayId} score=${homeScore}-${awayScore} ` +
      `winner=${winner} power_home=${homePower} power_away=${awayPower}`];
  }

  function rollback(args) {
    ensureKeys(args, ["steps"]);
    const steps = decodeInt(args, "steps", { required: true, low: 1, high: 1000 });
    const restored = journal.rollback(registry, steps);
    return [`OK ROLLBACK steps=${steps} restored=${restored} history=${journal.size()}`];
  }

  return { register, recruit, train, match, rollback };
}

module.exports = { createOperationEngine };
