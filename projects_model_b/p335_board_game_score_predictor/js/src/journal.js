"use strict";

function createJournal() {
  const entries = [];

  function recordRegister(playerId) {
    entries.push({ kind: "REGISTER", playerId });
  }

  function recordScore(playerId, gameCode, score, matches, total, best, last) {
    entries.push({
      kind: "RECORD",
      playerId,
      gameCode,
      score,
      matches,
      total,
      best,
      last
    });
  }

  function remaining() {
    return entries.length;
  }

  function rollback(registry, steps) {
    if (steps < 1 || steps > entries.length) {
      return null;
    }
    for (let index = 0; index < steps; index += 1) {
      const entry = entries.pop();
      if (entry.kind === "RECORD") {
        const player = registry.find(entry.playerId);
        if (player === undefined) {
          return null;
        }
        player.matches = entry.matches;
        player.total = entry.total;
        player.best = entry.best;
        player.last = entry.last;
        registry.popScore(entry.gameCode);
      } else if (!registry.remove(entry.playerId)) {
        return null;
      }
    }
    return entries.length;
  }

  return { entries, recordRegister, recordScore, remaining, rollback };
}

function replayDepth(journal, requested) {
  return requested >= 1 && requested <= journal.remaining();
}

module.exports = { createJournal, replayDepth };
