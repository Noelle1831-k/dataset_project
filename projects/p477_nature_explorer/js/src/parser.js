"use strict";

const KINDS = ["plant", "animal", "fungus", "bird"];
const HABITATS = ["forest", "meadow", "wetland", "mountain", "coast"];
const FIELDS = ["kind", "habitat", "rarity", "count", "name"];
const MAX_INT = 1000000000;

function tokenize(line) {
  const trimmed = line.trim();
  if (trimmed.length === 0) {
    return [];
  }
  return trimmed.split(/\s+/);
}

function parseInteger(text) {
  if (text.length === 0) {
    return null;
  }
  let start = text.charAt(0) === "-" ? 1 : 0;
  if (start === text.length) {
    return null;
  }
  let total = 0;
  for (let i = start; i < text.length; i += 1) {
    const code = text.charCodeAt(i);
    if (code < 48 || code > 57) {
      return null;
    }
    total = total * 10 + (code - 48);
    if (total > MAX_INT) {
      return null;
    }
  }
  return start === 1 ? -total : total;
}

function validName(text) {
  if (text.length < 1 || text.length > 32) {
    return false;
  }
  for (let i = 0; i < text.length; i += 1) {
    const code = text.charCodeAt(i);
    const letter = (code >= 65 && code <= 90) || (code >= 97 && code <= 122);
    const digit = code >= 48 && code <= 57;
    if (!letter && !digit && code !== 95 && code !== 45) {
      return false;
    }
  }
  return true;
}

function isKind(text) {
  return KINDS.includes(text);
}

function isHabitat(text) {
  return HABITATS.includes(text);
}

function isField(text) {
  return FIELDS.includes(text);
}

function parseId(text) {
  const value = parseInteger(text);
  return value === null || value <= 0 ? null : value;
}

function parseThreshold(text) {
  const value = parseInteger(text);
  return value === null || value < 0 || value > 100 ? null : value;
}

module.exports = {
  KINDS, HABITATS, FIELDS, tokenize, parseInteger, validName,
  isKind, isHabitat, isField, parseId, parseThreshold
};
