"use strict";

const DIGITS = "0123456789";

function tokenize(line) {
  const cleaned = line.trim();
  if (cleaned.length === 0) {
    return [];
  }
  return cleaned.split(/\s+/);
}

function parseInteger(text, low, high) {
  if (!text) {
    return { ok: false, value: 0 };
  }
  const body = text[0] === "+" || text[0] === "-" ? text.slice(1) : text;
  if (body.length === 0) {
    return { ok: false, value: 0 };
  }
  for (const ch of body) {
    if (DIGITS.indexOf(ch) < 0) {
      return { ok: false, value: 0 };
    }
  }
  const value = Number(text);
  if (!Number.isFinite(value) || !Number.isInteger(value)) {
    return { ok: false, value: 0 };
  }
  if (value < low || value > high) {
    return { ok: false, value: 0 };
  }
  return { ok: true, value };
}

function parseId(text) {
  return parseInteger(text, 1, 99999);
}

function parseTeam(text) {
  const word = text.toUpperCase();
  if (word === "RED" || word === "BLUE") {
    return { ok: true, value: word };
  }
  return { ok: false, value: "-" };
}

function parseMode(text) {
  const word = text.toUpperCase();
  if (word === "TDM" || word === "CTF") {
    return { ok: true, value: word };
  }
  return { ok: false, value: "-" };
}

function upperWord(text) {
  return text.toUpperCase();
}

function err(code) {
  return "ERR " + code;
}

module.exports = { tokenize, parseInteger, parseId, parseTeam, parseMode, upperWord, err };
