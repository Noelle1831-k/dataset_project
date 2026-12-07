"use strict";

const { undoMatch } = require("./domain");

function createJournal() {
  const entries = [];

  function recordCreate(name) {
    entries.push({ kind: "create", name });
  }

  function recordUpdate(name, oldLeague) {
    entries.push({ kind: "update", name, old: oldLeague });
  }

  function recordMatch(name, goals, assists, shots, possession, result, oldLast) {
    entries.push({ kind: "match", name, goals, assists, shots, possession, result, oldLast });
  }

  function size() {
    return entries.length;
  }

  function rollback(registry, steps) {
    let undone = 0;
    while (undone < steps && entries.length > 0) {
      const entry = entries.pop();
      const team = registry.get(entry.name);
      if (entry.kind === "create") {
        registry.remove(entry.name);
      } else if (entry.kind === "update" && team !== undefined) {
        team.league = entry.old;
      } else if (entry.kind === "match" && team !== undefined) {
        undoMatch(team, entry.goals, entry.assists, entry.shots,
          entry.possession, entry.result, entry.oldLast);
      }
      undone += 1;
    }
    return undone;
  }

  return { recordCreate, recordUpdate, recordMatch, size, rollback };
}

module.exports = { createJournal };
