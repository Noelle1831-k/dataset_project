"use strict";

const ERR_SYNTAX = "SYNTAX";
const ERR_ID = "ID";
const ERR_TYPE = "TYPE";
const ERR_ARG = "ARG";
const ERR_DUP = "DUP";
const ERR_NOENT = "NOENT";
const ERR_LIMIT = "LIMIT";
const ERR_STATE = "STATE";

const DOC_TYPES = ["LETTER", "MEMO", "REPORT", "SLIDES"];
const BLOCK_KINDS = ["TEXT", "TABLE", "IMAGE"];
const LAYOUT_STYLES = ["COMPACT", "NORMAL", "WIDE"];
const VERBS = ["DOC", "ADD", "EDIT", "DEL", "LAYOUT", "PAGE", "RANK", "STATS", "UNDO"];

function splitLine(line) {
  const tokens = line.trim().split(/\s+/).filter((token) => token.length > 0);
  if (tokens.length === 0) {
    return null;
  }
  return tokens;
}

function isPlainInt(text, low, high) {
  if (text === undefined || text === null || text === "") {
    return null;
  }
  if (text.length > 5) {
    return null;
  }
  for (let i = 0; i < text.length; i += 1) {
    const code = text.charCodeAt(i);
    if (code < 48 || code > 57) {
      return null;
    }
  }
  const value = parseInt(text, 10);
  if (value < low || value > high) {
    return null;
  }
  return value;
}

function isValidId(text) {
  if (typeof text !== "string" || text.length < 1 || text.length > 16) {
    return false;
  }
  return /^[A-Za-z0-9_-]+$/.test(text);
}

function isValidTitle(text) {
  if (typeof text !== "string" || text.length < 1 || text.length > 24) {
    return false;
  }
  for (let i = 0; i < text.length; i += 1) {
    const code = text.charCodeAt(i);
    if (code < 33 || code > 126) {
      return false;
    }
  }
  return true;
}

function isKnown(list, text) {
  return list.indexOf(text) >= 0;
}

function isValidType(text) {
  return isKnown(DOC_TYPES, text);
}

function isValidKind(text) {
  return isKnown(BLOCK_KINDS, text);
}

function isValidStyle(text) {
  return isKnown(LAYOUT_STYLES, text);
}

function parseCommand(tokens) {
  if (tokens === null || tokens.length === 0) {
    return null;
  }
  if (VERBS.indexOf(tokens[0]) < 0) {
    return null;
  }
  return tokens[0];
}

module.exports = {
  ERR_SYNTAX, ERR_ID, ERR_TYPE, ERR_ARG, ERR_DUP, ERR_NOENT, ERR_LIMIT, ERR_STATE,
  DOC_TYPES, BLOCK_KINDS, LAYOUT_STYLES,
  splitLine, isPlainInt, isValidId, isValidTitle, isValidType,
  isValidKind, isValidStyle, parseCommand
};
