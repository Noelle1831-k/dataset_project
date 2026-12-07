"use strict";

const TYPES = ["GRUNT", "HEAVY", "SNIPER", "BOSS"];
const WEAPONS = ["PISTOL", "RIFLE", "SHOTGUN"];
const COMMANDS = [
  "INIT", "SPAWN", "ENGAGE", "COVER", "STEP", "DESPAWN", "UNDO",
  "LIST", "QUERY", "RANK", "STATS", "QUIT",
];

function tokenize(line) {
  const trimmed = line.trim();
  if (trimmed === "") {
    return [];
  }
  return trimmed.split(/\s+/);
}

function tokenUpper(tok) {
  if (tok === undefined) {
    return "";
  }
  return tok.trim().toUpperCase();
}

function isDigit(ch) {
  return ch >= "0" && ch <= "9";
}

function isAlpha(ch) {
  return (ch >= "a" && ch <= "z") || (ch >= "A" && ch <= "Z");
}

function parseInteger(tok) {
  if (tok === undefined || tok.length === 0) {
    return { ok: false, value: 0 };
  }
  let pos = 0;
  let sign = 1;
  if (tok[0] === "+" || tok[0] === "-") {
    if (tok[0] === "-") {
      sign = -1;
    }
    pos = 1;
    if (pos === tok.length) {
      return { ok: false, value: 0 };
    }
  }
  let value = 0;
  while (pos < tok.length) {
    const ch = tok[pos];
    if (!isDigit(ch)) {
      return { ok: false, value: 0 };
    }
    value = value * 10 + (ch.charCodeAt(0) - 48);
    if (value > 1000000000) {
      return { ok: false, value: 0 };
    }
    pos += 1;
  }
  return { ok: true, value: sign * value };
}

function parseRange(tok, low, high) {
  const parsed = parseInteger(tok);
  if (!parsed.ok) {
    return { ok: false, value: 0 };
  }
  if (parsed.value < low || parsed.value > high) {
    return { ok: false, value: 0 };
  }
  return { ok: true, value: parsed.value };
}

function validId(tok) {
  if (tok === undefined || tok.length < 1 || tok.length > 8) {
    return false;
  }
  let pos = 0;
  while (pos < tok.length) {
    const ch = tok[pos];
    if (!(isAlpha(ch) || isDigit(ch) || ch === "_")) {
      return false;
    }
    pos += 1;
  }
  return true;
}

function validType(tok) {
  return TYPES.indexOf(tokenUpper(tok)) >= 0;
}

function validWeapon(tok) {
  return WEAPONS.indexOf(tokenUpper(tok)) >= 0;
}

function isCommand(tok) {
  return COMMANDS.indexOf(tokenUpper(tok)) >= 0;
}

module.exports = {
  TYPES, WEAPONS, COMMANDS, tokenize, tokenUpper, isDigit, isAlpha,
  parseInteger, parseRange, validId, validType, validWeapon, isCommand,
};
