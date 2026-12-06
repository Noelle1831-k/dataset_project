"use strict";

const THEMES = { forest: 3, ocean: 4, space: 5, castle: 6, city: 2 };
const CHARACTERS = { fox: 2, bear: 3, robot: 4, fairy: 5, dragon: 6 };
const MAX_SCENES = 12;


function tokenize(line) {
  const text = line.trim();
  if (!text) {
    return [];
  }
  return text.split(/\s+/);
}


function parse_int(tok, lo, hi) {
  if (tok === undefined || tok === null || tok === "") {
    return null;
  }
  let start = 0;
  if (tok[0] === "-") {
    start = 1;
  } else if (tok[0] === "+") {
    return null;
  }
  if (start >= tok.length) {
    return null;
  }
  for (let i = start; i < tok.length; i += 1) {
    const ch = tok[i];
    if (ch < "0" || ch > "9") {
      return null;
    }
  }
  const value = Number(tok);
  if (!Number.isInteger(value) || value < lo || value > hi) {
    return null;
  }
  return value === 0 ? 0 : value;
}


function valid_id(tok) {
  if (!tok || tok.length > 12) {
    return false;
  }
  if (tok[0] < "a" || tok[0] > "z") {
    return false;
  }
  for (let i = 0; i < tok.length; i += 1) {
    const ch = tok[i];
    const ok = (ch >= "a" && ch <= "z") || (ch >= "0" && ch <= "9") || ch === "_";
    if (!ok) {
      return false;
    }
  }
  return true;
}


function valid_title(tok) {
  if (!tok || tok.length > 24) {
    return false;
  }
  for (let i = 0; i < tok.length; i += 1) {
    const ch = tok[i];
    const ok = (ch >= "a" && ch <= "z") || (ch >= "0" && ch <= "9") || ch === "_" || ch === "-";
    if (!ok) {
      return false;
    }
  }
  return true;
}


function valid_theme(tok) {
  return tok !== undefined && tok !== null && Object.prototype.hasOwnProperty.call(THEMES, tok);
}


function valid_character(tok) {
  return tok !== undefined && tok !== null && Object.prototype.hasOwnProperty.call(CHARACTERS, tok);
}

module.exports = { THEMES, CHARACTERS, MAX_SCENES, tokenize, parse_int, valid_id, valid_title, valid_theme, valid_character };
