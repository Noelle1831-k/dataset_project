"use strict";

const COMMANDS = [
  "REGISTER",
  "FEED",
  "ENHANCE",
  "METRICS",
  "FILTER",
  "ROLLBACK",
  "INSPECT",
];
const STOP_WORDS = ["EXIT", "QUIT"];
const ID_LETTERS = "abcdefghijklmnopqrstuvwxyz0123456789_";
const MAX_ID_LENGTH = 24;
const MAX_INT_DIGITS = 9;

function splitFields(text) {
  const fields = [];
  if (!text) {
    return fields;
  }
  for (const part of text.split(/\s+/)) {
    const equals = part.indexOf("=");
    if (equals <= 0 || part.indexOf("=", equals + 1) >= 0) {
      return null;
    }
    const key = part.slice(0, equals);
    const value = part.slice(equals + 1);
    if (!value || fields.some((field) => field[0] === key)) {
      return null;
    }
    fields.push([key, value]);
  }
  return fields;
}

function parseInteger(text) {
  if (!text || text.length > MAX_INT_DIGITS) {
    return null;
  }
  const body = text[0] === "-" ? text.slice(1) : text;
  if (!body) {
    return null;
  }
  for (let index = 0; index < body.length; index += 1) {
    const code = body.charCodeAt(index);
    if (code < 48 || code > 57) {
      return null;
    }
  }
  const value = Number(text);
  return Number.isSafeInteger(value) ? value : null;
}

function decodeId(text) {
  if (!text || text.length > MAX_ID_LENGTH) {
    return null;
  }
  for (const char of text) {
    if (!ID_LETTERS.includes(char)) {
      return null;
    }
  }
  return text;
}

function decodeCommand(line) {
  const parts = line.trim().split(/\s+/);
  const head = parts[0];
  if (STOP_WORDS.includes(head)) {
    return { command: "EXIT", args: {}, error: null };
  }
  if (!COMMANDS.includes(head)) {
    return { command: null, args: {}, error: "UNKNOWN_CMD" };
  }
  const fields = splitFields(parts.slice(1).join(" "));
  if (fields === null) {
    return { command: head, args: {}, error: "SYNTAX" };
  }
  const args = {};
  for (const field of fields) {
    args[field[0]] = field[1];
  }
  return { command: head, args, error: null };
}

module.exports = { COMMANDS, parseInteger, decodeId, splitFields, decodeCommand };
