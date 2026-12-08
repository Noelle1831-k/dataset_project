"use strict";

const fs = require("fs");
const {
  tokenize, isIdentifier, isGameCode, isStrategy,
  checkedNumber, commandShape
} = require("./lexer");
const { createRegistry } = require("./registry");
const { createJournal, replayDepth } = require("./journal");
const { opRegister, opRecord, opPredict } = require("./ops");
const { buildLeaderboard, rangeScores } = require("./search");
const { formatStats, formatInspect, formatRollback } = require("./metrics");

function dispatch(tokens, registry, journal) {
  if (!commandShape(tokens)) {
    return { lines: ["ERR SYNTAX"], stop: false };
  }
  const name = tokens[0];
  if (name === "EXIT" || name === "QUIT") {
    return { lines: [], stop: true };
  }
  if (name === "REGISTER") {
    const playerId = tokens[1];
    const gameCode = tokens[2];
    if (!isIdentifier(playerId) || !isGameCode(gameCode)) {
      return { lines: ["ERR ARG"], stop: false };
    }
    const skill = checkedNumber(tokens[3], 0, 10000);
    if (skill.error !== null) {
      return { lines: ["ERR " + skill.error], stop: false };
    }
    if (!isStrategy(tokens[4])) {
      return { lines: ["ERR ARG"], stop: false };
    }
    return {
      lines: [opRegister(registry, journal, playerId, gameCode,
        skill.value, tokens[4])],
      stop: false
    };
  }
  if (name === "RECORD") {
    const playerId = tokens[1];
    if (!isIdentifier(playerId)) {
      return { lines: ["ERR ARG"], stop: false };
    }
    const score = checkedNumber(tokens[2], 0, 1000);
    if (score.error !== null) {
      return { lines: ["ERR " + score.error], stop: false };
    }
    const table = checkedNumber(tokens[3], 2, 8);
    if (table.error !== null) {
      return { lines: ["ERR " + table.error], stop: false };
    }
    return {
      lines: [opRecord(registry, journal, playerId, score.value, table.value)],
      stop: false
    };
  }
  if (name === "PREDICT") {
    const playerId = tokens[1];
    if (!isIdentifier(playerId)) {
      return { lines: ["ERR ARG"], stop: false };
    }
    const table = checkedNumber(tokens[2], 2, 8);
    if (table.error !== null) {
      return { lines: ["ERR " + table.error], stop: false };
    }
    return {
      lines: [opPredict(registry, playerId, table.value)],
      stop: false
    };
  }
  if (name === "LEADERBOARD") {
    if (!isGameCode(tokens[1])) {
      return { lines: ["ERR ARG"], stop: false };
    }
    let limit = 5;
    if (tokens.length === 3) {
      const parsed = checkedNumber(tokens[2], 1, 10);
      if (parsed.error !== null) {
        return { lines: ["ERR " + parsed.error], stop: false };
      }
      limit = parsed.value;
    }
    return {
      lines: buildLeaderboard(registry, tokens[1], limit),
      stop: false
    };
  }
  if (name === "INSPECT") {
    if (!isIdentifier(tokens[1])) {
      return { lines: ["ERR NOTFOUND"], stop: false };
    }
    const player = registry.find(tokens[1]);
    if (player === undefined) {
      return { lines: ["ERR NOTFOUND"], stop: false };
    }
    return { lines: [formatInspect(player)], stop: false };
  }
  if (name === "ROLLBACK") {
    const parsed = checkedNumber(tokens[1], 1, 1000);
    if (parsed.error !== null) {
      return { lines: ["ERR " + parsed.error], stop: false };
    }
    if (!replayDepth(journal, parsed.value)) {
      return { lines: ["ERR EMPTY"], stop: false };
    }
    const remaining = journal.rollback(registry, parsed.value);
    if (remaining === null) {
      return { lines: ["ERR EMPTY"], stop: false };
    }
    return { lines: [formatRollback(parsed.value, remaining)], stop: false };
  }
  if (name === "STATS") {
    if (!isGameCode(tokens[1])) {
      return { lines: ["ERR ARG"], stop: false };
    }
    const players = registry.playersForGame(tokens[1]);
    const values = rangeScores(registry, tokens[1], 0, 1000);
    return {
      lines: [formatStats(tokens[1], players.length, values)],
      stop: false
    };
  }
  return { lines: ["ERR SYNTAX"], stop: false };
}

function run(input) {
  const registry = createRegistry();
  const journal = createJournal();
  const output = [];
  const lines = input.split(/\r?\n/);
  for (let index = 0; index < lines.length; index += 1) {
    const tokens = tokenize(lines[index]);
    if (tokens.length === 0) {
      continue;
    }
    let result;
    try {
      result = dispatch(tokens, registry, journal);
    } catch (error) {
      result = { lines: ["ERR SYNTAX"], stop: false };
    }
    result.lines.forEach((line) => output.push(line));
    if (result.stop) {
      break;
    }
  }
  if (output.length > 0) {
    process.stdout.write(output.join("\n") + "\n");
  }
  return 0;
}

if (require.main === module) {
  run(fs.readFileSync(0, "utf8"));
}

module.exports = { dispatch, run };
