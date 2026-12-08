"use strict";

const MAX_TOKEN = 16;

function splitTokens(line) {
  return line.replace(/\t/g, " ").split(" ").filter((part) => part !== "");
}

function isAlpha(ch) {
  return (ch >= "a" && ch <= "z") || (ch >= "A" && ch <= "Z");
}

function isDigit(ch) {
  return ch >= "0" && ch <= "9";
}

function validKey(text) {
  if (text.length < 1 || text.length > MAX_TOKEN) return false;
  if (!isAlpha(text[0])) return false;
  for (let index = 1; index < text.length; index += 1) {
    const ch = text[index];
    if (!isAlpha(ch) && !isDigit(ch) && ch !== "_") return false;
  }
  return true;
}

function validTag(text) {
  if (text.length < 1 || text.length > MAX_TOKEN) return false;
  if (!isAlpha(text[0]) && !isDigit(text[0])) return false;
  for (let index = 1; index < text.length; index += 1) {
    const ch = text[index];
    if (!isAlpha(ch) && !isDigit(ch) && ch !== "_" && ch !== "-") return false;
  }
  return true;
}

function parseIntStrict(text) {
  if (typeof text !== "string" || text === "") return null;
  let body = text;
  if (text[0] === "+" || text[0] === "-") body = text.slice(1);
  if (body === "" || body.length > 15) return null;
  for (const ch of body) {
    if (!isDigit(ch)) return null;
  }
  const value = Number(text);
  if (!Number.isSafeInteger(value)) return null;
  return value;
}

function takeInt(args, key, required, fallback) {
  if (!Object.prototype.hasOwnProperty.call(args, key)) {
    return required ? { err: "ARG", value: fallback } : { err: null, value: fallback };
  }
  const value = parseIntStrict(args[key]);
  if (value === null) return { err: "SYNTAX", value: fallback };
  return { err: null, value };
}

function splitList(text) {
  return text.split(",").filter((part) => part !== "");
}

function parseLine(line) {
  const tokens = splitTokens(line);
  if (tokens.length === 0) return { err: "SYNTAX", command: "", args: {} };
  const command = tokens[0].toUpperCase();
  if (command.length < 1 || command.length > MAX_TOKEN || !validKey(command)) {
    return { err: "SYNTAX", command: "", args: {} };
  }
  const args = {};
  for (const token of tokens.slice(1)) {
    if (token.split("=").length !== 2) return { err: "SYNTAX", command, args: {} };
    const parts = token.split("=");
    const key = parts[0].toLowerCase();
    if (!validKey(key)) return { err: "SYNTAX", command, args: {} };
    if (Object.prototype.hasOwnProperty.call(args, key)) {
      return { err: "ARG", command, args: {} };
    }
    args[key] = parts[1];
  }
  return { err: null, command, args };
}

module.exports = {
  MAX_TOKEN,
  splitTokens,
  isAlpha,
  isDigit,
  validKey,
  validTag,
  parseIntStrict,
  takeInt,
  splitList,
  parseLine,
};
