"use strict";

// Domain entities and invariant checks; all score arithmetic stays integral.

const ACTIVE = "ACTIVE";
const PAUSED = "PAUSED";
const COMPLETE = "COMPLETE";
const STATUSES = [ACTIVE, PAUSED, COMPLETE];
const CATEGORIES = ["COMBAT", "EXPLORATION", "PUZZLE", "SOCIAL", "COLLECTION"];
const SORTS = ["id", "progress", "score", "difficulty"];
const ORDERS = ["asc", "desc"];

class DomainError extends Error {
  constructor(code) {
    super(code);
    this.code = code;
  }
}

function createQuest(id, name, category, difficulty, objectives, done, status, tags) {
  return { id, name, category, difficulty, objectives, done, status, tags };
}

function copyQuest(quest) {
  return createQuest(
    quest.id, quest.name, quest.category, quest.difficulty, quest.objectives,
    quest.done, quest.status, quest.tags.slice()
  );
}

function progressOf(quest) {
  return Math.trunc((quest.done * 10000) / quest.objectives);
}

function scoreOf(quest) {
  return quest.difficulty * 1000 + progressOf(quest);
}

function tagText(tags) {
  return tags.length ? tags.join(",") : "-";
}

function canonicalStatus(done, objectives, requested = null) {
  if (done === objectives) {
    return COMPLETE;
  }
  if (requested === COMPLETE) {
    throw new DomainError("STATE");
  }
  if (requested !== null && requested !== ACTIVE && requested !== PAUSED) {
    throw new DomainError("ENUM");
  }
  return requested || ACTIVE;
}

function validateQuest(quest) {
  if (quest.difficulty < 1 || quest.difficulty > 5) {
    throw new DomainError("RANGE");
  }
  if (quest.objectives < 1 || quest.objectives > 20) {
    throw new DomainError("RANGE");
  }
  if (quest.done < 0 || quest.done > quest.objectives) {
    throw new DomainError("RANGE");
  }
  if (!CATEGORIES.includes(quest.category)) {
    throw new DomainError("ENUM");
  }
  if (!STATUSES.includes(quest.status)) {
    throw new DomainError("ENUM");
  }
  if (quest.done === quest.objectives && quest.status !== COMPLETE) {
    throw new DomainError("STATE");
  }
  if (quest.done < quest.objectives && quest.status === COMPLETE) {
    throw new DomainError("STATE");
  }
  return quest;
}

module.exports = {
  ACTIVE,
  PAUSED,
  COMPLETE,
  STATUSES,
  CATEGORIES,
  SORTS,
  ORDERS,
  DomainError,
  createQuest,
  copyQuest,
  progressOf,
  scoreOf,
  tagText,
  canonicalStatus,
  validateQuest,
};
