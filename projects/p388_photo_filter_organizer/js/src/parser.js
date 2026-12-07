"use strict";

const MAX_TOKENS = 16;

function tokenize(line) {
  const trimmed = line.trim();
  if (trimmed.length === 0) {
    return [];
  }
  return trimmed.split(/\s+/);
}

function parseIntStrict(text) {
  if (text === null || text === undefined || text.length === 0) {
    return null;
  }
  if (!/^[+-]?\d+$/.test(text)) {
    return null;
  }
  const value = Number(text);
  if (!Number.isSafeInteger(value)) {
    return null;
  }
  return value;
}

function validToken(text, limit) {
  if (text === null || text === undefined || text.length === 0 || text.length > limit) {
    return false;
  }
  return /^[A-Za-z0-9_-]+$/.test(text);
}

function validTag(text) {
  return validToken(text, 16);
}

function parseTags(text) {
  if (text === "-") {
    return { tags: [], error: null };
  }
  if (text === "" || text.length > 127) {
    return { tags: null, error: "ERR TAGS" };
  }
  const parts = text.split(",");
  if (parts.length > 6) {
    return { tags: null, error: "ERR TAGS" };
  }
  const tags = [];
  for (let idx = 0; idx < parts.length; idx += 1) {
    const part = parts[idx];
    if (!validTag(part) || tags.includes(part)) {
      return { tags: null, error: "ERR TAGS" };
    }
    tags.push(part);
  }
  return { tags: tags, error: null };
}

function joinTags(tags) {
  if (tags.length === 0) {
    return "-";
  }
  return tags.join(",");
}

function withinRange(value, low, high) {
  return value !== null && value >= low && value <= high;
}

module.exports = {
  MAX_TOKENS,
  tokenize,
  parseIntStrict,
  validToken,
  validTag,
  parseTags,
  joinTags,
  withinRange,
};
