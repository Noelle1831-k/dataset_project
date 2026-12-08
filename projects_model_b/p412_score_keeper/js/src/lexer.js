"use strict";

const TEAM_MIN_LEN = 1;
const TEAM_MAX_LEN = 16;
const INT_MAX_DIGITS = 12;

function isAsciiLetter(char) {
  const code = char.charCodeAt(0);
  return (code >= 65 && code <= 90) || (code >= 97 && code <= 122);
}

function isAsciiDigit(char) {
  const code = char.charCodeAt(0);
  return code >= 48 && code <= 57;
}

function isTeamToken(text) {
  if (text.length < TEAM_MIN_LEN || text.length > TEAM_MAX_LEN) {
    return false;
  }
  if (!isAsciiDigit(text[0]) && !isAsciiLetter(text[0])) {
    return false;
  }
  for (let index = 1; index < text.length; index += 1) {
    const char = text[index];
    if (!isAsciiDigit(char) && !isAsciiLetter(char) && char !== "_" && char !== "-") {
      return false;
    }
  }
  return true;
}

function parseInteger(text, low, high) {
  if (text === undefined || text === null || text.length === 0) {
    return undefined;
  }
  let body = text;
  if (body[0] === "+" || body[0] === "-") {
    body = body.slice(1);
  }
  if (body.length === 0 || body.length > INT_MAX_DIGITS) {
    return undefined;
  }
  for (let index = 0; index < body.length; index += 1) {
    if (!isAsciiDigit(body[index])) {
      return undefined;
    }
  }
  const value = Number(text);
  if (!Number.isSafeInteger(value) || value < low || value > high) {
    return undefined;
  }
  return value;
}

function tokenizeLine(line) {
  const parts = line.trim().split(/\s+/);
  if (parts.length === 0 || parts[0] === "") {
    return { command: "", args: Object.create(null), error: null };
  }
  const command = parts[0].toUpperCase();
  if (!/^[A-Z]+$/.test(command)) {
    return { command: "", args: Object.create(null), error: "SYNTAX" };
  }
  const args = Object.create(null);
  for (let index = 1; index < parts.length; index += 1) {
    const part = parts[index];
    const pieces = part.split("=");
    if (pieces.length !== 2 || pieces[0] === "" || pieces[1] === "") {
      return { command: "", args: Object.create(null), error: "SYNTAX" };
    }
    const key = pieces[0].toLowerCase();
    const keyBody = key.replace(/_/g, "");
    if (!/^[a-z]+$/.test(keyBody) || args[key] !== undefined) {
      return { command: "", args: Object.create(null), error: "SYNTAX" };
    }
    args[key] = pieces[1];
  }
  return { command, args, error: null };
}

module.exports = { isTeamToken, parseInteger, tokenizeLine };
