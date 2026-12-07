"use strict";

function createJournal(capacity = 128) {
  const frames = [];

  function depth() {
    return frames.length;
  }

  function record(payload) {
    if (frames.length >= capacity) {
      frames.shift();
    }
    frames.push(payload);
  }

  function peek() {
    return frames.length === 0 ? undefined : frames[frames.length - 1];
  }

  function undo(repository, limit) {
    let applied = 0;
    while (applied < limit && frames.length > 0) {
      const payload = frames.pop();
      repository.restore(payload);
      applied += 1;
    }
    return applied;
  }

  function summary() {
    return "frames=" + frames.length + " capacity=" + capacity;
  }

  return { depth, record, peek, undo, summary };
}

function replayFrames(repository, frameList) {
  for (const payload of frameList) {
    repository.restore(payload);
  }
  return frameList.length;
}

function journalIsEmpty(journal) {
  return journal.depth() === 0;
}

module.exports = { createJournal, replayFrames, journalIsEmpty };
