"use strict";

const history = require("./history");
const { CommandError } = require("./parser");
const { MAX_HISTORY, newProject, newClip } = require("./store");

function createProject(store, pid, rows, cols) {
  if (store.project(pid) !== undefined) {
    throw new CommandError("EXISTS");
  }
  if (!store.hasProjectCapacity() || store.history.length >= MAX_HISTORY) {
    throw new CommandError("FULL");
  }
  history.record(store, "CREATE", pid, null, null);
  store.projects.set(pid, newProject(pid, rows, cols));
  return `OK CREATE ${pid} ${rows} ${cols}`;
}

function addClip(store, pid, cid, cell, durationMs, speedBp) {
  const project = store.project(pid);
  if (project === undefined) {
    throw new CommandError("NOT_FOUND");
  }
  if (store.clip(cid) !== undefined) {
    throw new CommandError("EXISTS");
  }
  if (!store.hasClipCapacity() || store.history.length >= MAX_HISTORY) {
    throw new CommandError("FULL");
  }
  if (cell >= store.cellCount(project)) {
    throw new CommandError("RANGE");
  }
  if (store.cellOwner(pid, cell) !== undefined) {
    throw new CommandError("OCCUPIED");
  }
  history.record(store, "ADD", pid, cid, null);
  store.clips.set(cid, newClip(cid, pid, cell, durationMs, speedBp));
  return `OK ADD ${cid} ${cell}`;
}

function moveClip(store, cid, cell) {
  const clip = store.clip(cid);
  if (clip === undefined) {
    throw new CommandError("NOT_FOUND");
  }
  const project = store.project(clip.projectId);
  if (cell >= store.cellCount(project)) {
    throw new CommandError("RANGE");
  }
  const owner = store.cellOwner(clip.projectId, cell);
  if (owner !== undefined && owner.id !== cid) {
    throw new CommandError("OCCUPIED");
  }
  if (store.history.length >= MAX_HISTORY) {
    throw new CommandError("FULL");
  }
  history.record(store, "MOVE", clip.projectId, cid, clip);
  clip.cell = cell;
  return `OK MOVE ${cid} ${cell}`;
}

function updateClip(store, cid, durationMs, speedBp) {
  const clip = store.clip(cid);
  if (clip === undefined) {
    throw new CommandError("NOT_FOUND");
  }
  if (store.history.length >= MAX_HISTORY) {
    throw new CommandError("FULL");
  }
  history.record(store, "UPDATE", clip.projectId, cid, clip);
  clip.durationMs = durationMs;
  clip.speedBp = speedBp;
  return `OK UPDATE ${cid} ${durationMs} ${speedBp}`;
}

function removeClip(store, cid) {
  const clip = store.clip(cid);
  if (clip === undefined) {
    throw new CommandError("NOT_FOUND");
  }
  if (store.history.length >= MAX_HISTORY) {
    throw new CommandError("FULL");
  }
  history.record(store, "REMOVE", clip.projectId, cid, clip);
  store.clips.delete(cid);
  return `OK REMOVE ${cid}`;
}

module.exports = {
  createProject,
  addClip,
  moveClip,
  updateClip,
  removeClip,
};
