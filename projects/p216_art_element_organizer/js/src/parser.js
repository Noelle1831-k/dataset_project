"use strict";

const MAX_WEIGHT = 10000;
const MAX_ID_LEN = 32;
const MAX_LABEL_LEN = 16;
const MAX_TAGS = 8;

function tokenize(line) {
  const stripped = line.trim();
  if (stripped.length === 0) {
    return [];
  }
  return stripped.split(/\s+/);
}

function parseInteger(token) {
  if (!token || !/^[+-]?\d+$/.test(token)) {
    return null;
  }
  const value = parseInt(token, 10);
  return Number.isSafeInteger(value) ? value : null;
}

function validIdentifier(token, limit) {
  if (!token || token.length < 1 || token.length > limit) {
    return false;
  }
  for (let index = 0; index < token.length; index += 1) {
    const code = token.charCodeAt(index);
    const digit = code >= 48 && code <= 57;
    const upper = code >= 65 && code <= 90;
    const lower = code >= 97 && code <= 122;
    if (!(digit || upper || lower || code === 95 || code === 45)) {
      return false;
    }
  }
  return true;
}

function parseTags(raw) {
  if (raw === "-") {
    return { tags: [], error: null };
  }
  const parts = raw.split(",");
  if (parts.length > MAX_TAGS) {
    return { tags: null, error: "RANGE" };
  }
  const tags = [];
  for (const part of parts) {
    if (!validIdentifier(part, MAX_LABEL_LEN)) {
      return { tags: null, error: "INPUT" };
    }
    if (tags.includes(part)) {
      return { tags: null, error: "DUP_TAG" };
    }
    tags.push(part);
  }
  return { tags, error: null };
}

function parseAssetFields(tokens, weightIndex) {
  if (tokens.length !== 4) {
    return { error: "ARGS" };
  }
  let assetId = tokens[0];
  let category = tokens[1];
  let weightRaw = tokens[2];
  if (weightIndex !== 1) {
    weightRaw = tokens[1];
    category = tokens[2];
  }
  const rawTags = tokens[3];
  if (!validIdentifier(assetId, MAX_ID_LEN)) {
    return { error: "INPUT" };
  }
  if (!validIdentifier(category, MAX_LABEL_LEN)) {
    return { error: "INPUT" };
  }
  const weight = parseInteger(weightRaw);
  if (weight === null) {
    return { error: "WEIGHT" };
  }
  if (weight < 0 || weight > MAX_WEIGHT) {
    return { error: "RANGE" };
  }
  const parsed = parseTags(rawTags);
  if (parsed.error) {
    return { error: parsed.error };
  }
  return { assetId, category, weight, tags: parsed.tags, error: null };
}

module.exports = {
  MAX_WEIGHT,
  MAX_ID_LEN,
  MAX_LABEL_LEN,
  MAX_TAGS,
  tokenize,
  parseInteger,
  validIdentifier,
  parseTags,
  parseAssetFields,
};
