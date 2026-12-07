"use strict";

// Token decoding and strict bounds checks for the line protocol.
const ERR_SYNTAX = "SYNTAX";
const ERR_ARG = "ARG";

function parseSlug(text) {
  if (!text || text.length > 24) return null;
  if (text[0] < "a" || text[0] > "z") return null;
  for (const ch of text) {
    const valid = (ch >= "a" && ch <= "z") || (ch >= "0" && ch <= "9");
    if (!valid && ch !== "_" && ch !== "-") return null;
  }
  return text;
}

function parseIntStrict(text, low, high) {
  if (!text) return null;
  let total = 0;
  for (const ch of text) {
    if (ch < "0" || ch > "9") return null;
    total = total * 10 + (ch.charCodeAt(0) - 48);
    if (total > high) return null;
  }
  return total >= low ? total : null;
}

function parseLine(line) {
  const body = line.trim();
  if (!body) return null;
  const parts = body.split(/\s+/);
  const command = parts[0].toUpperCase();
  if (!/^[A-Z]+$/.test(command)) return { command, values: {}, error: ERR_SYNTAX };
  const values = {};
  for (const token of parts.slice(1)) {
    const split = token.split("=");
    if (split.length !== 2 || !split[0] || !split[1]) {
      return { command, values: {}, error: ERR_SYNTAX };
    }
    const key = split[0].toLowerCase();
    if (!/^[a-z_]+$/.test(key)) {
      return { command, values: {}, error: ERR_SYNTAX };
    }
    if (Object.prototype.hasOwnProperty.call(values, key)) {
      return { command, values: {}, error: ERR_ARG };
    }
    values[key] = split[1];
  }
  return { command, values, error: null };
}

function checkKeys(values, allowed) {
  for (const key of Object.keys(values)) {
    if (!allowed.includes(key)) return false;
  }
  return true;
}

function decodeSkill(values, requireAll) {
  const allowed = ["skill", "attr", "complexity", "progression"];
  if (!checkKeys(values, allowed) || values.skill === undefined) return null;
  const skill = parseSlug(values.skill);
  if (skill === null) return null;
  const attr = parseIntStrict(values.attr || "", 0, 100);
  const complexity = parseIntStrict(values.complexity || "", 1, 10);
  const progression = parseIntStrict(values.progression || "", 0, 100);
  if (requireAll && (attr === null || complexity === null || progression === null)) {
    return null;
  }
  if (!requireAll && attr === null && complexity === null && progression === null) {
    return null;
  }
  return { skill, attr, complexity, progression };
}

module.exports = {
  parseLine,
  parseSlug,
  parseIntStrict,
  checkKeys,
  decodeSkill,
};
