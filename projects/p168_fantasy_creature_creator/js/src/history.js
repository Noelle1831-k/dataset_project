"use strict";

// Undo stack recording successful mutations and replaying inverses.

const parser = require("./parser");
const analytics = require("./analytics");

function push(world, entry) {
  world.history.push(entry);
}

function undoOne(world) {
  if (world.history.length === 0) {
    return false;
  }
  const entry = world.history.pop();
  if (entry.kind === "add") {
    world.remove(entry.cid);
    return true;
  }
  if (entry.kind === "update") {
    const creature = world.find(entry.cid);
    if (creature !== undefined) {
      const current = creature.cost;
      analytics.rewriteQuality(creature, entry.slot, entry.oldQuality);
      world.totalCost += creature.cost - current;
    }
    return true;
  }
  if (entry.kind === "delete") {
    world.insert(entry.creature);
    return true;
  }
  return false;
}

function cmdUndo(world, toks) {
  if (toks.length !== 2) {
    return ["ERR ARGS"];
  }
  const n = parser.parseUint(toks[1]);
  if (n === null) {
    return ["ERR INT"];
  }
  if (n > 1000) {
    return ["ERR RANGE"];
  }
  let applied = 0;
  while (applied < n) {
    if (!undoOne(world)) {
      break;
    }
    applied += 1;
  }
  return [`OK UNDO ${applied}`];
}

module.exports = { push, undoOne, cmdUndo };
