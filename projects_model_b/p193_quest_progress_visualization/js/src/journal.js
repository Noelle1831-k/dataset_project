"use strict";

const { cloneQuest } = require("./domain");

const MAX_SNAPSHOTS = 1024;

function clonePayload(payload) {
  return { quests: payload.quests.map((quest) => cloneQuest(quest)),
    xp: payload.xp, rev: payload.rev };
}

function createJournal() {
  const snapshots = [];
  return {
    reset(payload) {
      snapshots.length = 0;
      snapshots.push(clonePayload(payload));
    },
    canCheckpoint() { return snapshots.length < MAX_SNAPSHOTS; },
    checkpoint(payload) {
      if (!this.canCheckpoint()) throw new Error("FULL");
      snapshots.push(clonePayload(payload));
    },
    revision() { return snapshots.length - 1; },
    restore(targetRevision) {
      if (targetRevision < 0 || targetRevision >= snapshots.length) {
        throw new Error("EMPTY");
      }
      return clonePayload(snapshots[targetRevision]);
    },
    truncate(targetRevision) {
      const keep = Math.max(0, targetRevision) + 1;
      snapshots.length = keep;
    },
    size() { return snapshots.length; }
  };
}

module.exports = { createJournal, clonePayload, MAX_SNAPSHOTS };
