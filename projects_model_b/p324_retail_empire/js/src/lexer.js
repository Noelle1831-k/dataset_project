"use strict";

const MAX_ARGS = 4;

function isAsciiWord(text) {
  if (!text || text.length > 24) return false;
  for (const ch of text) {
    const code = ch.charCodeAt(0);
    const alpha = (code >= 48 && code <= 57) ||
      (code >= 65 && code <= 90) || (code >= 97 && code <= 122);
    if (!alpha && ch !== "_" && ch !== "-") return false;
  }
  return true;
}

function parseInteger(text, low, high) {
  if (!text || text.length > 18 || !/^[0-9]+$/.test(text)) return null;
  const value = Number(text);
  if (!Number.isSafeInteger(value) || value < low || value > high) return null;
  return value;
}

function validateId(text) {
  return isAsciiWord(text) && text.length <= 12;
}

function validateSku(text) {
  return isAsciiWord(text) && text.length <= 10;
}

function parseLine(line) {
  const text = line.trim();
  if (!text) return null;
  const tokens = text.split(/[ \t\r\n]+/);
  if (tokens.length > MAX_ARGS + 1) return { ok: false, code: "SYNTAX" };
  for (const token of tokens.slice(1)) {
    if (token.length > 24) return { ok: false, code: "SYNTAX" };
  }
  return { ok: true, cmd: tokens[0].toUpperCase(), args: tokens.slice(1) };
}

module.exports = { parseLine, parseInteger, validateId, validateSku };
