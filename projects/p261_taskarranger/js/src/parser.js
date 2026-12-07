"use strict";

const CATEGORIES = ["WORK", "PERSONAL", "STUDY", "HOME"];
const DAY_MINUTES = 1440;
const MAX_ID = 16;
const MAX_TITLE = 24;
const MAX_PRIO = 5;
const MAX_DUR = 480;
const SLOT_STEP = 5;

function isDigit(ch) {
  return ch >= "0" && ch <= "9";
}

function isAlpha(ch) {
  return (ch >= "a" && ch <= "z") || (ch >= "A" && ch <= "Z");
}

function tokenize(line) {
  const trimmed = line.trim();
  if (trimmed === "") {
    return [];
  }
  return trimmed.split(/\s+/);
}

function parseInteger(token) {
  if (!token) {
    return null;
  }
  let body = token;
  let sign = 1;
  if (body[0] === "-") {
    sign = -1;
    body = body.slice(1);
  }
  if (body.length === 0 || body.length > 7) {
    return null;
  }
  let value = 0;
  for (let i = 0; i < body.length; i += 1) {
    const ch = body[i];
    if (!isDigit(ch)) {
      return null;
    }
    value = value * 10 + (ch.charCodeAt(0) - 48);
  }
  return sign * value;
}

function validId(text) {
  if (!text || text.length > MAX_ID) {
    return false;
  }
  for (let i = 0; i < text.length; i += 1) {
    const ch = text[i];
    if (isAlpha(ch) || isDigit(ch) || ch === "_") {
      continue;
    }
    return false;
  }
  return true;
}

function validTitle(text) {
  if (!text || text.length > MAX_TITLE) {
    return false;
  }
  for (let i = 0; i < text.length; i += 1) {
    const ch = text[i];
    if (isAlpha(ch) || isDigit(ch) || ch === "_" || ch === "-") {
      continue;
    }
    return false;
  }
  return true;
}

function validCategory(text) {
  return CATEGORIES.indexOf(text) >= 0;
}

function validPriority(value) {
  return value !== null && value >= 1 && value <= MAX_PRIO;
}

function validDuration(value) {
  if (value === null) {
    return false;
  }
  if (value < SLOT_STEP || value > MAX_DUR) {
    return false;
  }
  return value % SLOT_STEP === 0;
}

function validStart(value) {
  if (value === null) {
    return false;
  }
  if (value === -1) {
    return true;
  }
  if (value < 0 || value > DAY_MINUTES) {
    return false;
  }
  return value % SLOT_STEP === 0;
}

function validSpan(start, duration) {
  if (start === -1) {
    return true;
  }
  return start + duration <= DAY_MINUTES;
}

module.exports = {
  CATEGORIES,
  DAY_MINUTES,
  MAX_ID,
  MAX_TITLE,
  MAX_PRIO,
  MAX_DUR,
  SLOT_STEP,
  tokenize,
  parseInteger,
  validId,
  validTitle,
  validCategory,
  validPriority,
  validDuration,
  validStart,
  validSpan,
};
