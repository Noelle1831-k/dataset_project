"use strict";

const { DomainError, STATUS_ACTIVE, STATUS_READY, STATUS_COMPLETED,
  buildQuest, cloneQuest, percentBps, refreshStatus, validateProgress } = require("./domain");
const { createJournal } = require("./journal");
const { createRegistry, MAX_QUESTS } = require("./registry");

const MAX_ROLLBACK = 100;
const MAX_AMOUNT = 1000;

function createEngine() {
  let registry = createRegistry();
  const journal = createJournal();
  let xp = 0;
  let rev = 0;

  function payload() {
    return { quests: registry.allQuests().map(cloneQuest), xp, rev };
  }

  function commit() {
    if (!journal.canCheckpoint()) throw new DomainError("FULL");
    rev += 1;
    journal.checkpoint(payload());
  }

  journal.reset(payload());

  return {
    get registry() { return registry; },
    get xp() { return xp; },
    get revision() { return rev; },
    register(questId, reward, targets) {
      if (registry.find(questId) !== undefined) throw new DomainError("DUPLICATE");
      if (registry.size() >= MAX_QUESTS) throw new DomainError("FULL");
      const quest = buildQuest(questId, reward, targets);
      registry.add(quest);
      commit();
      return [`OK REGISTER id=${questId} objectives=${targets.length} reward=${reward}`];
    },
    advance(questId, objectiveNo, amount) {
      const quest = registry.find(questId);
      if (quest === undefined) throw new DomainError("NOT_FOUND");
      if (objectiveNo < 1 || objectiveNo > quest.targets.length) throw new DomainError("ARG");
      if (amount < 1 || amount > MAX_AMOUNT) throw new DomainError("ARG");
      const oldStatus = quest.status;
      const index = objectiveNo - 1;
      const applied = validateProgress(quest, index, amount);
      quest.progress[index] += applied;
      refreshStatus(quest);
      commit();
      const lines = [`OK ADVANCE id=${questId} obj=${objectiveNo} progress=${quest.progress[index]} target=${quest.targets[index]} percent=${percentBps(quest)} status=${quest.status === STATUS_READY ? "READY" : "ACTIVE"}`];
      if (oldStatus === STATUS_ACTIVE && quest.status === STATUS_READY) {
        lines.push(`ALERT READY id=${questId}`);
      }
      return lines;
    },
    complete(questId) {
      const quest = registry.find(questId);
      if (quest === undefined) throw new DomainError("NOT_FOUND");
      if (quest.status !== STATUS_READY) throw new DomainError("STATE");
      quest.status = STATUS_COMPLETED;
      xp += quest.reward;
      commit();
      return [`OK COMPLETE id=${questId} earned=${quest.reward} total=${xp}`];
    },
    rollback(steps) {
      if (steps < 1 || steps > MAX_ROLLBACK) throw new DomainError("ARG");
      if (rev === 0) throw new DomainError("EMPTY");
      const actual = Math.min(steps, rev);
      const target = rev - actual;
      const state = journal.restore(target);
      registry = createRegistry();
      for (const quest of state.quests) registry.add(quest);
      xp = state.xp;
      rev = state.rev;
      journal.truncate(target);
      return [`OK ROLLBACK rev=${rev} undone=${actual}`];
    }
  };
}

module.exports = { createEngine, MAX_ROLLBACK, MAX_AMOUNT };
