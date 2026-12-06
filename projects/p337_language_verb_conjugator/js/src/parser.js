"use strict";

const TENSES = ["pres", "pret", "fut", "impf", "subj"];
const PERSONS = ["1s", "2s", "3s", "1p", "2p", "3p"];
const GROUPS = ["ar", "er", "ir", "irr"];
const LANGS = ["es", "fr", "it", "pt"];

function tokenize(line) {
  const trimmed = line.trim();
  if (trimmed.length === 0) {
    return [];
  }
  return trimmed.split(/\s+/);
}

function isLowerWord(tok, lo, hi) {
  if (tok === undefined || tok === null) {
    return false;
  }
  if (tok.length < lo || tok.length > hi) {
    return false;
  }
  for (let i = 0; i < tok.length; i += 1) {
    const ch = tok[i];
    if (ch < "a" || ch > "z") {
      return false;
    }
  }
  return true;
}

function isId(tok) {
  if (tok === undefined || tok === null) {
    return false;
  }
  const n = tok.length;
  if (n < 1 || n > 16) {
    return false;
  }
  const first = tok[0];
  if (first < "a" || first > "z") {
    return false;
  }
  for (let i = 1; i < n; i += 1) {
    const ch = tok[i];
    const low = ch >= "a" && ch <= "z";
    const digit = ch >= "0" && ch <= "9";
    if (!low && !digit && ch !== "_") {
      return false;
    }
  }
  return true;
}

function isWord(tok, lo, hi) {
  return isLowerWord(tok, lo, hi);
}

function isMember(tok, table) {
  let idx = 0;
  while (idx < table.length) {
    if (table[idx] === tok) {
      return true;
    }
    idx += 1;
  }
  return false;
}

function isLang(tok) {
  return isMember(tok, LANGS);
}

function isGroup(tok) {
  return isMember(tok, GROUPS);
}

function isTense(tok) {
  return isMember(tok, TENSES);
}

function isPerson(tok) {
  return isMember(tok, PERSONS);
}

function parseRange(tok, lo, hi) {
  if (tok === undefined || tok === null || tok.length === 0) {
    return null;
  }
  let total = 0;
  for (let i = 0; i < tok.length; i += 1) {
    const ch = tok[i];
    if (ch < "0" || ch > "9") {
      return null;
    }
    total = total * 10 + (ch.charCodeAt(0) - 48);
    if (total > hi) {
      return null;
    }
  }
  if (total < lo) {
    return null;
  }
  return total;
}

function findIndex(tok, table) {
  let idx = 0;
  while (idx < table.length) {
    if (table[idx] === tok) {
      return idx;
    }
    idx += 1;
  }
  return -1;
}

function isKey(tok) {
  return tok === "stem" || tok === "inf" || tok === "group";
}

module.exports = {
  TENSES, PERSONS, GROUPS, LANGS, tokenize, isId, isWord, isLang,
  isGroup, isTense, isPerson, parseRange, findIndex, isKey,
};
