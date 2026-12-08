"use strict";

const FORMATS = ["JPEG", "PNG", "GIF"];
const MODES = ["FIT", "CROP", "STRETCH"];
const COMMANDS = ["REGISTER", "RESIZE", "REMOVE", "ROLLBACK", "FILTER", "LEADERBOARD", "REPORT"];

function tokenize(line) {
  const parts = line.trim().split(/\s+/);
  if (parts.length === 0 || parts[0] === "") {
    return [];
  }
  parts[0] = parts[0].toUpperCase();
  return parts;
}

function decodeInt(text, low, high) {
  if (!text || !/^[+-]?[0-9]+$/.test(text)) {
    return null;
  }
  const value = parseInt(text, 10);
  if (!Number.isSafeInteger(value) || value < low || value > high) {
    return null;
  }
  return value;
}

function validId(text) {
  return typeof text === "string" && /^[A-Za-z0-9_-]{1,24}$/.test(text);
}

function decodeEnum(text, choices) {
  if (text === undefined) {
    return null;
  }
  const value = text.toUpperCase();
  return choices.indexOf(value) >= 0 ? value : null;
}

module.exports = { FORMATS, MODES, COMMANDS, tokenize, decodeInt, validId, decodeEnum };
