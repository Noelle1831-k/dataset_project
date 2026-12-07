"use strict";

const SPECIES = ["deer", "fox", "owl", "otter", "bear", "heron"];
const ZONES = ["A", "B", "C", "D"];

function tokenize(line) {
  const tokens = [];
  let current = "";
  for (let i = 0; i < line.length; i += 1) {
    const ch = line[i];
    if (ch === " " || ch === "\t" || ch === "\r") {
      if (current.length > 0) {
        tokens.push(current);
        current = "";
      }
    } else {
      current += ch;
    }
  }
  if (current.length > 0) {
    tokens.push(current);
  }
  return tokens;
}

function parse_int(token) {
  if (token === undefined || token === null || token === "") {
    return null;
  }
  let index = 0;
  let sign = 1;
  if (token[0] === "+" || token[0] === "-") {
    sign = token[0] === "-" ? -1 : 1;
    index = 1;
    if (index >= token.length) {
      return null;
    }
  }
  let value = 0;
  let digits = 0;
  while (index < token.length) {
    const ch = token[index];
    if (ch < "0" || ch > "9") {
      return null;
    }
    value = value * 10 + (ch.charCodeAt(0) - 48);
    digits += 1;
    if (value > 1000000) {
      return null;
    }
    index += 1;
  }
  if (digits === 0) {
    return null;
  }
  return sign * value;
}

function is_letter(ch) {
  return (ch >= "a" && ch <= "z") || (ch >= "A" && ch <= "Z");
}

function valid_id(token) {
  if (token === undefined || token.length < 1 || token.length > 16) {
    return false;
  }
  if (!is_letter(token[0])) {
    return false;
  }
  for (let i = 0; i < token.length; i += 1) {
    const ch = token[i];
    if (!is_letter(ch) && !(ch >= "0" && ch <= "9") && ch !== "_") {
      return false;
    }
  }
  return true;
}

function parse_species(token) {
  for (let i = 0; i < SPECIES.length; i += 1) {
    if (token === SPECIES[i]) {
      return SPECIES[i];
    }
  }
  return null;
}

function parse_zone(token) {
  for (let i = 0; i < ZONES.length; i += 1) {
    if (token === ZONES[i]) {
      return ZONES[i];
    }
  }
  return null;
}

function parse_range(token, low, high) {
  const value = parse_int(token);
  if (value === null) {
    return null;
  }
  if (value < low || value > high) {
    return null;
  }
  return value;
}

module.exports = {
  SPECIES,
  ZONES,
  tokenize,
  parse_int,
  valid_id,
  parse_species,
  parse_zone,
  parse_range,
};
