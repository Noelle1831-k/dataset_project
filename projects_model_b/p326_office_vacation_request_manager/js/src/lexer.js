"use strict";

const MAX_ARGS = 16;
const MAX_TOKEN_LEN = 64;

function fail(code) {
  const error = new Error(code);
  error.code = code;
  return error;
}

function tokenize(line) {
  const text = line.trim();
  if (!text) return null;
  const parts = text.split(/\s+/);
  if (parts.length > MAX_ARGS + 1) throw fail("SYNTAX");
  const command = parts[0];
  if (command.includes("=") || !/^[A-Za-z0-9]+$/.test(command) || command.length > 12) {
    throw fail("SYNTAX");
  }
  return { command: command.toUpperCase(), raw: parts.slice(1) };
}

function parseArgs(raw) {
  if (raw.length > MAX_ARGS) throw fail("SYNTAX");
  const args = {};
  for (const token of raw) {
    if (!token.includes("=") || token.length > MAX_TOKEN_LEN) throw fail("SYNTAX");
    const split = token.indexOf("=");
    const key = token.slice(0, split);
    const value = token.slice(split + 1);
    if (!key || !value || !/^[a-z]+$/.test(key)) throw fail("SYNTAX");
    if (Object.prototype.hasOwnProperty.call(args, key)) throw fail("SYNTAX");
    args[key] = value;
  }
  return args;
}

function requireKeys(args, required, optional = []) {
  const allowed = new Set([...required, ...optional]);
  for (const key of Object.keys(args)) {
    if (!allowed.has(key)) throw fail("ARG");
  }
  for (const key of required) {
    if (!Object.prototype.hasOwnProperty.call(args, key)) throw fail("ARG");
  }
}

function parseInteger(text, low, high) {
  if (!/^\d{1,12}$/.test(text)) throw fail("ARG");
  const value = parseInt(text, 10);
  if (value < low || value > high) throw fail("ARG");
  return value;
}

function validText(text, maximum) {
  return Boolean(text) && text.length <= maximum && /^[A-Za-z0-9_-]+$/.test(text);
}

function parseText(text, maximum) {
  if (!validText(text, maximum)) throw fail("ARG");
  return text;
}

function dateOrdinal(year, month, day) {
  const y = year - (month <= 2 ? 1 : 0);
  const era = Math.floor(y / 400);
  const yoe = y - era * 400;
  const mp = month + (month > 2 ? -3 : 9);
  const doy = Math.floor((153 * mp + 2) / 5) + day - 1;
  const doe = yoe * 365 + Math.floor(yoe / 4) - Math.floor(yoe / 100) + doy;
  return era * 146097 + doe - 719468;
}

function parseDate(text) {
  if (!/^\d{8}$/.test(text)) throw fail("ARG");
  const year = parseInt(text.slice(0, 4), 10);
  const month = parseInt(text.slice(4, 6), 10);
  const day = parseInt(text.slice(6, 8), 10);
  if (year < 2000 || year > 2099 || month < 1 || month > 12 || day < 1) throw fail("ARG");
  const leap = year % 4 === 0 && (year % 100 !== 0 || year % 400 === 0);
  const limits = [31, leap ? 29 : 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31];
  if (day > limits[month - 1]) throw fail("ARG");
  return dateOrdinal(year, month, day);
}

module.exports = {
  tokenize, parseArgs, requireKeys, parseInteger, validText, parseText,
  dateOrdinal, parseDate,
};
