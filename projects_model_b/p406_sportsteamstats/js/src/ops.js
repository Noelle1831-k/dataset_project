"use strict";

const {
  GOALS_MAX, ASSISTS_MAX, SHOTS_MAX, POSSESSION_MAX,
  createGame, createTeam,
} = require("./domain");
const {
  LexError, parseIdText, parseInteger, parseNameText, validateKeys,
} = require("./lexer");
const { createRegistry } = require("./registry");
const { createJournal } = require("./journal");

const MUTATION_FIELDS = {
  goals: [0, GOALS_MAX],
  assists: [0, ASSISTS_MAX],
  shots: [0, SHOTS_MAX],
  possession: [0, POSSESSION_MAX],
};

function createOperationEngine() {
  const registry = createRegistry();
  const journal = createJournal();

  function register(pairs) {
    validateKeys(pairs, ["id", "name"]);
    const teamId = parseIdText(pairs.id);
    const name = parseNameText(pairs.name);
    if (registry.get(teamId) !== undefined) throw new LexError("DUP");
    const before = registry.snapshot();
    registry.add(createTeam(teamId, name));
    journal.capture(before);
    return ["OK REGISTER id=" + teamId];
  }

  function record(pairs) {
    validateKeys(pairs, ["team", "goals", "assists", "shots", "possession"]);
    const team = requireTeam(pairs.team);
    const goals = parseInteger(pairs.goals, 0, GOALS_MAX);
    const assists = parseInteger(pairs.assists, 0, ASSISTS_MAX);
    const shots = parseInteger(pairs.shots, 0, SHOTS_MAX);
    const possession = parseInteger(pairs.possession, 0, POSSESSION_MAX);
    if (goals > shots) throw new LexError("CONFLICT");
    const before = registry.snapshot();
    const gid = team.nextGid;
    team.games.push(createGame(gid, goals, assists, shots, possession));
    team.nextGid += 1;
    registry.recount();
    journal.capture(before);
    return ["OK RECORD team=" + team.teamId + " game=" + String(gid)];
  }

  function update(pairs) {
    validateKeys(pairs, ["team", "game", "field", "value"]);
    const team = requireTeam(pairs.team);
    const game = requireGame(team, parseInteger(pairs.game, 1, 1000000));
    const field = pairs.field;
    if (!Object.prototype.hasOwnProperty.call(MUTATION_FIELDS, field)) {
      throw new LexError("ARG");
    }
    const bounds = MUTATION_FIELDS[field];
    const value = parseInteger(pairs.value, bounds[0], bounds[1]);
    const candidate = { ...game };
    candidate[field] = value;
    if (candidate.goals > candidate.shots) throw new LexError("CONFLICT");
    const before = registry.snapshot();
    game[field] = value;
    journal.capture(before);
    return ["OK UPDATE team=" + team.teamId + " game=" + String(game.gid) +
      " field=" + field];
  }

  function remove(pairs) {
    validateKeys(pairs, ["team", "game"]);
    const team = requireTeam(pairs.team);
    const gid = parseInteger(pairs.game, 1, 1000000);
    const game = requireGame(team, gid);
    const before = registry.snapshot();
    team.games.splice(team.games.indexOf(game), 1);
    registry.recount();
    journal.capture(before);
    return ["OK REMOVE team=" + team.teamId + " game=" + String(gid)];
  }

  function rollback(pairs) {
    validateKeys(pairs, ["steps"]);
    const steps = parseInteger(pairs.steps, 1, 1000000);
    if (!journal.canRollback(steps)) throw new LexError("EMPTY");
    const saved = journal.unwind(steps);
    registry.restore(saved);
    return ["OK ROLLBACK steps=" + String(steps) + " teams=" + String(registry.count())];
  }

  function requireTeam(raw) {
    const teamId = parseIdText(raw);
    const team = registry.get(teamId);
    if (team === undefined) throw new LexError("NOT_FOUND");
    return team;
  }

  function requireGame(team, gid) {
    const game = team.games.find((item) => item.gid === gid);
    if (game === undefined) throw new LexError("NOT_FOUND");
    return game;
  }

  return { registry, journal, register, record, update, remove, rollback };
}

module.exports = { createOperationEngine };
