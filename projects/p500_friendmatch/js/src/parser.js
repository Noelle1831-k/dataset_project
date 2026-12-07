"use strict";
const ID_RE = /^[A-Za-z0-9][A-Za-z0-9_-]{0,15}$/;
const WORD_RE = /^[A-Za-z][A-Za-z0-9_-]{0,15}$/;
const TAG_RE = /^[a-z0-9][a-z0-9_-]{0,11}$/;

function tokenize(line) {
  return line.trim().split(/\s+/).filter((part) => part.length > 0);
}

function parseInteger(token) {
  if (token === undefined || token === null) {
    return null;
  }
  const text = token.trim();
  if (!/^[+-]?[0-9]+$/.test(text)) {
    return null;
  }
  const value = Number(text);
  if (!Number.isInteger(value) || value < -1000000 || value > 1000000) {
    return null;
  }
  return value;
}

function parseId(token) {
  if (token === undefined || !ID_RE.test(token)) {
    return null;
  }
  return token;
}

function parseWord(token) {
  if (token === undefined || !WORD_RE.test(token)) {
    return null;
  }
  return token;
}

function parseInterests(text, limit = 6) {
  if (text === undefined || text === null || text === "") {
    return null;
  }
  const raw = text.split(",");
  if (raw.length < 1 || raw.length > limit) {
    return null;
  }
  const tags = [];
  const seen = new Set();
  for (const part of raw) {
    if (part === "") {
      return null;
    }
    const tag = part.toLowerCase();
    if (!TAG_RE.test(tag) || seen.has(tag)) {
      return null;
    }
    seen.add(tag);
    tags.push(tag);
  }
  return tags;
}

function containsInterest(profile, tag) {
  return profile.interests.includes(tag);
}

function normalizeCity(token) {
  const city = parseWord(token);
  return city === null ? null : city.toLowerCase();
}

module.exports = {
  tokenize,
  parseInteger,
  parseId,
  parseWord,
  parseInterests,
  containsInterest,
  normalizeCity,
};
