"use strict";

const { CmdError, KINDS, parseInteger, requireArity } = require("./parser");
const { rankEnemies } = require("./ranking");

function matches(enemy, kind) {
  if (kind === "ALL") {
    return true;
  }
  return enemy.kind === kind;
}

function filterEnemies(state, kind) {
  const found = [];
  for (const enemy of state.enemies) {
    if (matches(enemy, kind)) {
      found.push(enemy);
    }
  }
  return found;
}

function cmdList(state, args) {
  if (!state.initialized) {
    throw new CmdError("NO_INIT");
  }
  requireArity(args, 2);
  const kind = args[0];
  if (kind !== "ALL" && !KINDS.includes(kind)) {
    throw new CmdError("KIND");
  }
  const limit = parseInteger(args[1], 0, 1000, "LIMIT");
  const ordered = rankEnemies(filterEnemies(state, kind));
  const stop = limit === 0 ? ordered.length : Math.min(limit, ordered.length);
  const lines = ["LIST count=" + stop];
  for (let pos = 0; pos < stop; pos += 1) {
    const enemy = ordered[pos];
    lines.push(
      "ENEMY id=" + enemy.eid + " kind=" + enemy.kind + " hp=" + enemy.hp +
        " bounty=" + enemy.bounty + " dist=" + enemy.dist + " speed=" + enemy.speed
    );
  }
  return lines;
}

module.exports = { matches, filterEnemies, cmdList };
