"use strict";

// Summary entities, protocol status codes and field invariants.

const OK = 0;
const ERR_SYNTAX = 1;
const ERR_ARG = 2;
const ERR_CMD = 3;
const ERR_DUP = 4;
const ERR_NOTFOUND = 5;
const ERR_EMPTY = 6;
const ERR_FULL = 7;

const CODE_TEXT = {
  [ERR_SYNTAX]: "SYNTAX",
  [ERR_ARG]: "ARG",
  [ERR_CMD]: "CMD",
  [ERR_DUP]: "DUP",
  [ERR_NOTFOUND]: "NOTFOUND",
  [ERR_EMPTY]: "EMPTY",
  [ERR_FULL]: "FULL",
};

const ID_MAX = 32;
const TITLE_MAX = 48;
const CATEGORY_MAX = 20;
const PAGES_MIN = 1;
const PAGES_MAX = 5000;
const RATING_MIN = 0;
const RATING_MAX = 10000;
const MINUTES_MIN = 1;
const MINUTES_MAX = 1440;

function codeText(code) {
  return CODE_TEXT[code] !== undefined ? CODE_TEXT[code] : "ARG";
}

function isAlnum(code) {
  return (code >= 48 && code <= 57) || (code >= 65 && code <= 90) ||
    (code >= 97 && code <= 122);
}

function validWord(text, limit, allowPunct) {
  if (typeof text !== "string" || text.length === 0 || text.length > limit) {
    return false;
  }
  for (const ch of text) {
    const code = ch.charCodeAt(0);
    if (code < 33 || code > 126 || ch === "=") {
      return false;
    }
    if (!allowPunct && !isAlnum(code) && ch !== "_" && ch !== "-") {
      return false;
    }
  }
  return true;
}

function validId(text) {
  return validWord(text, ID_MAX, false);
}

function createSummary(sid, title, category, pages, rating, minutes) {
  return { sid, title, category, pages, rating, minutes };
}

function snapshot(record) {
  return [record.sid, record.title, record.category,
    record.pages, record.rating, record.minutes];
}

function changed(record, updates) {
  return createSummary(
    record.sid,
    updates.title !== undefined ? updates.title : record.title,
    updates.category !== undefined ? updates.category : record.category,
    updates.pages !== undefined ? updates.pages : record.pages,
    updates.rating !== undefined ? updates.rating : record.rating,
    updates.minutes !== undefined ? updates.minutes : record.minutes
  );
}

function restore(data) {
  return createSummary(data[0], data[1], data[2], data[3], data[4], data[5]);
}

module.exports = {
  OK, ERR_SYNTAX, ERR_ARG, ERR_CMD, ERR_DUP, ERR_NOTFOUND, ERR_EMPTY, ERR_FULL,
  ID_MAX, TITLE_MAX, CATEGORY_MAX,
  PAGES_MIN, PAGES_MAX, RATING_MIN, RATING_MAX, MINUTES_MIN, MINUTES_MAX,
  codeText, validWord, validId, createSummary, snapshot, changed, restore,
};
