"use strict";

const MAX_CAT = 16;
const MAX_CENTS = 1000000000000000;

const ERR_SYNTAX = "ERR SYNTAX";
const ERR_ARGS = "ERR ARGS";
const ERR_DUP = "ERR DUP";
const ERR_DOMAIN = "ERR DOMAIN";
const ERR_MISSING = "ERR MISSING";

const COMMANDS = [
  "INCOME", "EXPENSE", "DEL", "SETGOAL", "LIST", "REPORT",
  "OPTIMIZE", "SUGGEST", "UNDO", "STATS",
];

const MIN_ARGC = {
  INCOME: 3,
  EXPENSE: 4,
  DEL: 2,
  SETGOAL: 3,
  OPTIMIZE: 2,
  SUGGEST: 2,
};

function tokenize(line) {
  const trimmed = line.trim();
  if (trimmed === "") {
    return [];
  }
  return trimmed.split(/\s+/);
}

function isIntToken(tok) {
  if (!tok) {
    return false;
  }
  const body = tok[0] === "-" ? tok.slice(1) : tok;
  if (body === "" || !/^[0-9]+$/.test(body)) {
    return false;
  }
  if (body.length > 1 && body[0] === "0") {
    return false;
  }
  return body.length < 20;
}

function toCents(tok) {
  if (!isIntToken(tok)) {
    return null;
  }
  return Number(tok);
}

function validCat(cat) {
  if (!cat || cat.length > MAX_CAT) {
    return false;
  }
  for (const ch of cat) {
    if (!((ch >= "a" && ch <= "z") || (ch >= "0" && ch <= "9") || ch === "_")) {
      return false;
    }
  }
  return true;
}

function validId(ident) {
  if (!ident || ident.length > 12) {
    return false;
  }
  for (const ch of ident) {
    const lower = ch >= "a" && ch <= "z";
    const upper = ch >= "A" && ch <= "Z";
    const digit = ch >= "0" && ch <= "9";
    if (!(lower || upper || digit || ch === "-" || ch === "_")) {
      return false;
    }
  }
  return true;
}

function arityError(cmd, toks) {
  if (Object.prototype.hasOwnProperty.call(MIN_ARGC, cmd)) {
    return toks.length === MIN_ARGC[cmd] ? null : ERR_ARGS;
  }
  return toks.length > 2 ? ERR_ARGS : null;
}

module.exports = {
  MAX_CAT, MAX_CENTS,
  ERR_SYNTAX, ERR_ARGS, ERR_DUP, ERR_DOMAIN, ERR_MISSING,
  COMMANDS, MIN_ARGC,
  tokenize, isIntToken, toCents, validCat, validId, arityError,
};
