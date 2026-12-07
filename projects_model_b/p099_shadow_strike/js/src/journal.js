"use strict";

class JournalError extends Error {
  constructor(code) {
    super(code);
    this.code = code;
  }
}

function createJournal(capacity = 2048) {
  const entries = [];

  function append(entry) {
    if (entries.length >= capacity) {
      entries.shift();
    }
    entries.push(entry);
  }

  return {
    clear() {
      entries.length = 0;
    },
    depth() {
      return entries.length;
    },
    recordDeploy(kind, entityId) {
      append({ kind, firstId: entityId });
    },
    recordStrike(
      agentId,
      targetId,
      score,
      strikes,
      detections,
      targetActive,
      alert,
      turn,
      status,
      silentHits
    ) {
      append({
        kind: "strike",
        firstId: agentId,
        secondId: targetId,
        score,
        strikes,
        detections,
        targetActive,
        alert,
        turn,
        status,
        silentHits,
      });
    },
    rollback(steps, registry, mission) {
      if (steps < 1) {
        throw new JournalError("RANGE");
      }
      if (entries.length === 0) {
        throw new JournalError("EMPTY");
      }
      if (steps > entries.length) {
        throw new JournalError("LIMIT");
      }
      let reverted = 0;
      while (reverted < steps) {
        const entry = entries.pop();
        if (entry.kind === "agent") {
          registry.removeAgent(entry.firstId);
        } else if (entry.kind === "target") {
          registry.removeTarget(entry.firstId);
        } else if (entry.kind === "strike") {
          const agent = registry.getAgent(entry.firstId);
          const target = registry.getTarget(entry.secondId);
          agent.score = entry.score;
          agent.strikes = entry.strikes;
          agent.detections = entry.detections;
          target.active = entry.targetActive;
          mission.alert = entry.alert;
          mission.turn = entry.turn;
          mission.status = entry.status;
          mission.silentHits = entry.silentHits;
        }
        reverted += 1;
      }
      return reverted;
    },
  };
}

module.exports = { JournalError, createJournal };
