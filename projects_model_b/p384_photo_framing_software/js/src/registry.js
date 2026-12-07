"use strict";

// Indexed frame repository implemented as a private-Map closure.
const { DomainError, compareIds } = require("./domain");

function createRegistry() {
  const frames = new Map();
  let additions = 0;
  let removals = 0;

  function count() {
    return frames.size;
  }

  function contains(frameId) {
    return frames.has(frameId);
  }

  function get(frameId) {
    const frame = frames.get(frameId);
    if (frame === undefined) throw new DomainError("NOT_FOUND");
    return frame;
  }

  function add(frame) {
    if (frames.has(frame.frameId)) throw new DomainError("CONFLICT");
    frames.set(frame.frameId, frame);
    additions += 1;
  }

  function replace(frame) {
    if (!frames.has(frame.frameId)) throw new DomainError("NOT_FOUND");
    frames.set(frame.frameId, frame);
  }

  function remove(frameId) {
    if (!frames.has(frameId)) throw new DomainError("NOT_FOUND");
    frames.delete(frameId);
    removals += 1;
  }

  function allFrames() {
    const ids = Array.from(frames.keys()).sort(compareIds);
    return ids.map((id) => frames.get(id));
  }

  function snapshot() {
    return new Map(frames);
  }

  function restore(saved) {
    frames.clear();
    for (const [id, frame] of saved.entries()) frames.set(id, frame);
  }

  function stats() {
    return { additions, removals, live: frames.size };
  }

  return { count, contains, get, add, replace, remove, allFrames, snapshot, restore, stats };
}

module.exports = { createRegistry };
