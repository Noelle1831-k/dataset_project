"use strict";

const { createCliError } = require("./lexer");
const { cloneTrack } = require("./domain");

function createJournal() {
  const entries = [];

  function record(kind, prior, existed, revision, trackId) {
    const identity = trackId !== undefined ? trackId : (prior ? prior.trackId : "");
    entries.push({
      kind, trackId: identity, prior: cloneTrack(prior), existed, priorRevision: revision,
    });
  }

  function depth() {
    return entries.length;
  }

  function rollback(registry, steps) {
    if (steps < 1 || steps > entries.length) throw createCliError("RANGE", "steps=" + String(steps));
    let restoredRevision = registry.revision();
    for (let index = 0; index < steps; index += 1) {
      const entry = entries.pop();
      restoredRevision = entry.priorRevision;
      if (!entry.existed) registry.drop(entry.trackId);
      else registry.replace(entry.prior);
    }
    registry.setRevision(restoredRevision);
    return restoredRevision;
  }

  function lastKind() {
    return entries.length ? entries[entries.length - 1].kind : "";
  }

  return { record, depth, rollback, lastKind };
}

module.exports = { createJournal };
