"use strict";

// Deterministic token and scalar decoding for the line protocol.
const KEY_RE = /^[a-z][a-z0-9_]*$/;
const NAME_RE = /^[A-Za-z0-9][A-Za-z0-9_.-]*$/;
const INT_RE = /^-[0-9]+$|^[0-9]+$/;
const DATE_RE = /^[0-9]{8}$/;
const COMMAND_RE = /^[A-Z]+$/;
const MAX_LINE = 4096;

class InputError extends Error {
  constructor(code, detail = "") {
    super(code);
    this.code = code;
    this.detail = detail;
  }
}

function splitLine(line) {
  if (line.length > MAX_LINE) {
    throw new InputError("SYNTAX", "line-too-long");
  }
  const trimmed = line.trim();
  return trimmed.length === 0 ? [] : trimmed.split(/\s+/);
}

function validName(value, maximum) {
  if (typeof value !== "string" || value.length === 0 || value.length > maximum || !NAME_RE.test(value)) {
    throw new InputError("ARG", "bad-name");
  }
  return value;
}

function parseIntStrict(text, low, high) {
  if (!INT_RE.test(text)) {
    throw new InputError("ARG", "not-integer");
  }
  const value = Number(text);
  if (!Number.isSafeInteger(value) || value < low || value > high) {
    throw new InputError("RANGE", "integer-range");
  }
  return value;
}

function parseDate(text) {
  if (!DATE_RE.test(text)) {
    throw new InputError("ARG", "date-format");
  }
  const year = Number(text.slice(0, 4));
  const month = Number(text.slice(4, 6));
  const day = Number(text.slice(6, 8));
  if (year < 2000 || year > 2099) {
    throw new InputError("RANGE", "date-range");
  }
  const days = [31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31];
  if ((year % 4 === 0 && year % 100 !== 0) || year % 400 === 0) {
    days[1] = 29;
  }
  if (month < 1 || month > 12 || day < 1 || day > days[month - 1]) {
    throw new InputError("RANGE", "date-calendar");
  }
  return Number(text);
}

function decodeCommand(line) {
  const tokens = splitLine(line);
  if (tokens.length === 0) {
    throw new InputError("SYNTAX", "empty-command");
  }
  const command = tokens[0].toUpperCase();
  if (command.includes("=") || !COMMAND_RE.test(command)) {
    throw new InputError("SYNTAX", "bad-command");
  }
  const args = {};
  for (let index = 1; index < tokens.length; index += 1) {
    const token = tokens[index];
    const parts = token.split("=");
    if (parts.length !== 2) {
      throw new InputError("SYNTAX", "bad-argument");
    }
    const key = parts[0].toLowerCase();
    const value = parts[1];
    if (!KEY_RE.test(key) || value.length === 0) {
      throw new InputError("SYNTAX", "bad-key-value");
    }
    if (Object.prototype.hasOwnProperty.call(args, key)) {
      throw new InputError("SYNTAX", "duplicate-key");
    }
    args[key] = value;
  }
  return { command, args };
}

module.exports = {
  InputError,
  splitLine,
  validName,
  parseIntStrict,
  parseDate,
  decodeCommand,
};
