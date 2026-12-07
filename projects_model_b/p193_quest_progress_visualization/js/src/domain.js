"use strict";

const STATUS_ACTIVE = 0;
const STATUS_READY = 1;
const STATUS_COMPLETED = 2;
const STATUS_NAMES = ["ACTIVE", "READY", "COMPLETED"];
const MAX_OBJECTIVES = 4;
const MAX_REWARD = 100000;
const MAX_TARGET = 1000;

class DomainError extends Error {
  constructor(code) {
    super(code);
    this.code = code;
  }
}

function statusName(status) {
  if (status >= 0 && status < STATUS_NAMES.length) {
    return STATUS_NAMES[status];
  }
  return "UNKNOWN";
}

function statusValue(name) {
  const index = STATUS_NAMES.indexOf(name);
  if (index < 0) throw new DomainError("ARG");
  return index;
}

function buildQuest(questId, reward, targets) {
  if (!questId || targets.length < 1 || targets.length > MAX_OBJECTIVES) {
    throw new DomainError("ARG");
  }
  if (reward < 0 || reward > MAX_REWARD) throw new DomainError("ARG");
  for (const target of targets) {
    if (target < 1 || target > MAX_TARGET) throw new DomainError("ARG");
  }
  return { id: questId, reward, targets: targets.slice(), progress: targets.map(() => 0), status: STATUS_ACTIVE };
}

function cloneQuest(quest) {
  return { id: quest.id, reward: quest.reward, targets: quest.targets.slice(),
    progress: quest.progress.slice(), status: quest.status };
}

function totalTarget(quest) {
  return quest.targets.reduce((total, value) => total + value, 0);
}

function totalProgress(quest) {
  return quest.progress.reduce((total, value) => total + value, 0);
}

function percentBps(quest) {
  const denominator = totalTarget(quest);
  if (denominator <= 0) return 0;
  return Math.floor((totalProgress(quest) * 10000) / denominator);
}

function allObjectivesDone(quest) {
  for (let index = 0; index < quest.targets.length; index += 1) {
    if (quest.progress[index] < quest.targets[index]) return false;
  }
  return true;
}

function refreshStatus(quest) {
  if (quest.status === STATUS_COMPLETED) return quest.status;
  quest.status = allObjectivesDone(quest) ? STATUS_READY : STATUS_ACTIVE;
  return quest.status;
}

function validateProgress(quest, objectiveIndex, amount) {
  if (quest.status !== STATUS_ACTIVE) throw new DomainError("STATE");
  if (objectiveIndex < 0 || objectiveIndex >= quest.targets.length) throw new DomainError("ARG");
  if (amount < 1 || amount > 1000) throw new DomainError("ARG");
  if (quest.progress[objectiveIndex] >= quest.targets[objectiveIndex]) throw new DomainError("STATE");
  return Math.min(amount, quest.targets[objectiveIndex] - quest.progress[objectiveIndex]);
}

function snapshotRow(quest) {
  return `id=${quest.id} status=${statusName(quest.status)} reward=${quest.reward} progress=${totalProgress(quest)} percent=${percentBps(quest)}`;
}

module.exports = { STATUS_ACTIVE, STATUS_READY, STATUS_COMPLETED, STATUS_NAMES,
  DomainError, statusName, statusValue, buildQuest, cloneQuest, totalTarget,
  totalProgress, percentBps, allObjectivesDone, refreshStatus, validateProgress,
  snapshotRow, MAX_OBJECTIVES, MAX_REWARD, MAX_TARGET };
