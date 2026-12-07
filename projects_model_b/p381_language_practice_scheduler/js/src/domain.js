"use strict";

const SKILLS = ["vocab", "grammar", "listening", "speaking", "reading", "writing"];
const STATUS_PLANNED = "planned";
const STATUS_COMPLETED = "completed";
const SCORE_MIN = 0;
const SCORE_MAX = 10000;
const MIN_PLAN = 5;
const MAX_PLAN = 600;
const MAX_ID = 999999;

class DomainError extends Error {
  constructor(code) {
    super(code);
    this.code = code;
  }
}

function createSession(sid, lang, skill, minutes, difficulty) {
  if (!SKILLS.includes(skill)) {
    throw new DomainError("BAD_SKILL");
  }
  if (minutes < MIN_PLAN || minutes > MAX_PLAN) {
    throw new DomainError("RANGE");
  }
  if (difficulty < 1 || difficulty > 5) {
    throw new DomainError("RANGE");
  }
  return {
    sid,
    lang,
    skill,
    minutes,
    difficulty,
    status: STATUS_PLANNED,
    actual: 0,
    score: 0,
    logs: 0,
  };
}

function copySession(session) {
  return {
    sid: session.sid,
    lang: session.lang,
    skill: session.skill,
    minutes: session.minutes,
    difficulty: session.difficulty,
    status: session.status,
    actual: session.actual,
    score: session.score,
    logs: session.logs,
  };
}

function applyLog(session, minutes, score) {
  if (minutes < 1 || minutes > MAX_PLAN) {
    throw new DomainError("RANGE");
  }
  if (score < SCORE_MIN || score > SCORE_MAX) {
    throw new DomainError("RANGE");
  }
  session.actual += minutes;
  session.logs += 1;
  session.status = STATUS_COMPLETED;
  if (score > session.score) {
    session.score = score;
  }
  return session;
}

function paceBps(session) {
  if (session.minutes <= 0) {
    return 0;
  }
  return Math.floor((session.actual * 10000) / session.minutes);
}

function isOverrun(session) {
  return session.actual > session.minutes ? 1 : 0;
}

function sessionRow(session) {
  return "ROW id=" + session.sid + " lang=" + session.lang
    + " skill=" + session.skill + " minutes=" + session.minutes
    + " difficulty=" + session.difficulty + " score=" + session.score
    + " status=" + session.status + " actual=" + session.actual;
}

module.exports = {
  SKILLS,
  STATUS_PLANNED,
  STATUS_COMPLETED,
  SCORE_MIN,
  SCORE_MAX,
  MIN_PLAN,
  MAX_PLAN,
  MAX_ID,
  DomainError,
  createSession,
  copySession,
  applyLog,
  paceBps,
  isOverrun,
  sessionRow,
};
