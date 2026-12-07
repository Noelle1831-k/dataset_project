"use strict";

const { allowOnly, parseUint, protocolError, requireField } = require("./lexer");
const {
  TARGETS,
  createPlayer,
  scoreGame,
  validateDifficulty,
  validateGame,
  validateName,
  validateTheme,
} = require("./domain");

function createOperationEngine(repository, journal) {
  function register(fields) {
    allowOnly(fields, ["name", "theme", "difficulty"]);
    const name = validateName(requireField(fields, "name"));
    const theme = validateTheme(requireField(fields, "theme"));
    const difficulty = validateDifficulty(requireField(fields, "difficulty"));
    if (repository.get(name) !== null) {
      throw protocolError("DUPLICATE");
    }
    journal.record(repository, "REGISTER");
    repository.add(createPlayer(name, theme, difficulty));
    return `OK REGISTER name=${name} theme=${theme} difficulty=${difficulty}`;
  }

  function update(fields) {
    allowOnly(fields, ["name", "theme", "difficulty"]);
    const name = validateName(requireField(fields, "name"));
    if (!("theme" in fields) && !("difficulty" in fields)) {
      throw protocolError("ARG");
    }
    const theme = "theme" in fields ? validateTheme(fields.theme) : null;
    const difficulty = "difficulty" in fields
      ? validateDifficulty(fields.difficulty) : null;
    const player = repository.get(name);
    if (player === null) {
      throw protocolError("NOT_FOUND");
    }
    journal.record(repository, "UPDATE");
    if (theme !== null) {
      player.theme = theme;
    }
    if (difficulty !== null) {
      player.difficulty = difficulty;
    }
    return `OK UPDATE name=${name} theme=${player.theme} difficulty=${player.difficulty}`;
  }

  function remove(fields) {
    allowOnly(fields, ["name"]);
    const name = validateName(requireField(fields, "name"));
    if (repository.get(name) === null) {
      throw protocolError("NOT_FOUND");
    }
    journal.record(repository, "REMOVE");
    repository.remove(name);
    return `OK REMOVE name=${name}`;
  }

  function play(fields) {
    allowOnly(fields, ["player", "moves", "matches", "time_ms"]);
    const name = validateName(requireField(fields, "player"));
    const moves = parseUint(requireField(fields, "moves"));
    const matches = parseUint(requireField(fields, "matches"));
    const timeMs = parseUint(requireField(fields, "time_ms"));
    const player = repository.get(name);
    if (player === null) {
      throw protocolError("NOT_FOUND");
    }
    validateGame(player, moves, matches, timeMs);
    const score = scoreGame(moves, matches, timeMs, player.difficulty);
    journal.record(repository, "PLAY");
    player.games += 1;
    player.totalMoves += moves;
    player.totalMatches += matches;
    player.totalTimeMs += timeMs;
    if (matches === TARGETS[player.difficulty]) {
      player.completedGames += 1;
    }
    player.lastScore = score;
    const newBest = score > player.bestScore ? 1 : 0;
    if (newBest === 1) {
      player.bestScore = score;
    }
    return `OK PLAY name=${name} score=${score} best=${player.bestScore} new_best=${newBest}`;
  }

  return { register, update, remove, play };
}

module.exports = { createOperationEngine };
