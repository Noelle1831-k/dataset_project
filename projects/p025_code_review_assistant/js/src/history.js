"use strict";

const { fmt2 } = require("./algo");

function applyUndo(engine, k) {
  let applied = 0;
  while (applied < k && engine.history.length > 0) {
    const rec = engine.history.pop();
    if (rec.op === "ADD") {
      engine.entries.delete(rec.id);
      if (rec.id < engine.nextHint) {
        engine.nextHint = rec.id;
      }
    } else {
      engine.entries.set(rec.id, rec.before);
    }
    applied += 1;
  }
  return [`UNDO ${k} applied=${applied} entries=${engine.entries.size}`];
}

function historyLines(ent) {
  const out = [`HISTORY ${ent.id} revs=${ent.rev}`];
  for (const point of ent.history) {
    out.push(`  r${point.rev} chars=${point.chars} score=${fmt2(point.score)}`);
  }
  return out;
}

module.exports = { applyUndo, historyLines };
