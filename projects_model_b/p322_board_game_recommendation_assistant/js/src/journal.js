"use strict";

const { DomainError } = require("./domain");

const HISTORY_LIMIT = 512;

function createJournal() {
  const entries = [];

  function available() {
    return entries.length;
  }

  function capture(games, pref) {
    entries.push({ games: games.slice(), pref });
    if (entries.length > HISTORY_LIMIT) entries.shift();
  }

  function rollback(steps, registry) {
    const count = entries.length;
    if (count === 0) throw new DomainError("EMPTY_HISTORY");
    if (steps < 1 || steps > count) throw new DomainError("RANGE", `steps=${steps} available=${count}`);
    const index = count - steps;
    const target = entries[index];
    registry.restore(target.games);
    entries.splice(index, steps);
    return { target, remaining: entries.length };
  }

  return { available, capture, rollback };
}

module.exports = { createJournal };
