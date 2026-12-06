"use strict";

const { CommandError } = require("./parser");
const { MAX_HISTORY } = require("./store");

function canRecord(store) {
  return store.history.length < MAX_HISTORY;
}

function copyClip(prior) {
  if (prior === null || prior === undefined) {
    return null;
  }
  return {
    id: prior.id,
    projectId: prior.projectId,
    cell: prior.cell,
    durationMs: prior.durationMs,
    speedBp: prior.speedBp,
  };
}

function record(store, kind, projectId, clipId, prior) {
  store.history.push({
    kind,
    projectId,
    clipId,
    prior: copyClip(prior),
  });
}

function undo(store) {
  if (store.history.length === 0) {
    throw new CommandError("UNDO_EMPTY");
  }
  const entry = store.history.pop();
  if (entry.kind === "CREATE") {
    store.projects.delete(entry.projectId);
  } else if (entry.kind === "ADD") {
    store.clips.delete(entry.clipId);
  } else if (entry.prior !== null) {
    store.clips.set(entry.clipId, copyClip(entry.prior));
  }
  return entry.kind;
}

module.exports = { canRecord, copyClip, record, undo };
