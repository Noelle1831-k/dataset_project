"use strict";

const KINDS = ["DRONE", "TURRET", "BOSS"];
const MODULES = ["WEAPON", "SHIELD", "ENGINE"];

function splitTokens(line) {
  return line.split(/\s+/);
}

function parseInteger(tok) {
  if (tok === undefined || tok === null || tok.length === 0) {
    return null;
  }
  let start = 0;
  if (tok.charAt(0) === "-" || tok.charAt(0) === "+") {
    start = 1;
    if (tok.length === 1) {
      return null;
    }
  }
  let i = start;
  while (i < tok.length) {
    const ch = tok.charAt(i);
    if (ch < "0" || ch > "9") {
      return null;
    }
    i += 1;
  }
  return Number(tok);
}

function inRange(value, lo, hi) {
  return value !== null && value >= lo && value <= hi;
}

function validId(tok) {
  if (tok === undefined || tok === null) {
    return false;
  }
  if (tok.length < 1 || tok.length > 16) {
    return false;
  }
  let i = 0;
  while (i < tok.length) {
    const ch = tok.charAt(i);
    const digit = ch >= "0" && ch <= "9";
    const letter = (ch >= "a" && ch <= "z") || (ch >= "A" && ch <= "Z");
    if (!digit && !letter && ch !== "_") {
      return false;
    }
    i += 1;
  }
  return true;
}

function indexOf(table, tok) {
  let i = 0;
  while (i < table.length) {
    if (table[i] === tok) {
      return i;
    }
    i += 1;
  }
  return -1;
}

function kindIndex(tok) {
  return indexOf(KINDS, tok);
}

function moduleIndex(tok) {
  return indexOf(MODULES, tok);
}


function err(code) {
  return "ERR " + code;
}

module.exports = {
  KINDS,
  MODULES,
  splitTokens,
  parseInteger,
  inRange,
  validId,
  kindIndex,
  moduleIndex,
  err,
};
