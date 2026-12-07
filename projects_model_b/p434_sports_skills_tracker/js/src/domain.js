"use strict";

const MIN_LEVEL = 1;
const MAX_LEVEL = 5;
const MAX_TARGET = 100000;
const MAX_REPS = 10000;
const MAX_SCORE = 100;

function createSkill(sid, name, sport, level, target) {
  if (!sid || !name || !sport) return null;
  if (level < MIN_LEVEL || level > MAX_LEVEL) return null;
  if (target < 1 || target > MAX_TARGET) return null;
  return {
    sid,
    name,
    sport,
    level,
    target,
    reps: 0,
    sessions: 0,
    best: 0,
    last: 0,
  };
}

function copySkill(record) {
  return {
    sid: record.sid,
    name: record.name,
    sport: record.sport,
    level: record.level,
    target: record.target,
    reps: record.reps,
    sessions: record.sessions,
    best: record.best,
    last: record.last,
  };
}

module.exports = { MIN_LEVEL, MAX_LEVEL, MAX_TARGET, MAX_REPS, MAX_SCORE, createSkill, copySkill };
