"use strict";

const ROLES = ["TANK", "HEAL", "DPS", "SUPPORT"];
const MAX_ID = 16;

function parseInteger(text, low, high) {
  if (!text) { return null; }
  let body = text;
  if (text[0] === "+" || text[0] === "-") { body = text.slice(1); }
  if (!body) { return null; }
  for (const ch of body) {
    if (ch < "0" || ch > "9") { return null; }
  }
  const value = Number(text);
  if (!Number.isSafeInteger(value) || value < low || value > high) { return null; }
  return value;
}

function validId(text) {
  if (text.length === 0 || text.length > MAX_ID) { return false; }
  for (const ch of text) {
    const alpha = (ch >= "a" && ch <= "z") || (ch >= "A" && ch <= "Z");
    if (!alpha && !(ch >= "0" && ch <= "9") && ch !== "_") { return false; }
  }
  return true;
}

function validRole(text) {
  return ROLES.includes(text);
}

function expectArgs(tokens, count) {
  if (tokens.length !== count) { return null; }
  return tokens.slice(1);
}

module.exports = { ROLES, MAX_ID, parseInteger, validId, validRole, expectArgs };
