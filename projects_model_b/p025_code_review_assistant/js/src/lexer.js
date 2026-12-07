"use strict";

const ID_RE = /^[A-Za-z0-9_-]{1,16}$/;
const RULE_RE = /^[A-Z0-9_]{2,16}$/;
const LANGS = ["py", "js", "cpp", "c"];

function fail(code) { throw new Error(code); }

function parseInteger(text, low, high) {
  if (typeof text !== "string" || !/^[+-]?\d+$/.test(text)) fail("ARG");
  const value = Number(text);
  if (!Number.isSafeInteger(value) || value < low || value > high) fail("RANGE");
  return value;
}

function validateId(value) {
  if (typeof value !== "string" || !ID_RE.test(value)) fail("ARG");
  return value;
}

function parseLine(line) {
  const parts = line.trim().split(/\s+/);
  if (parts.length === 0 || parts[0] === "") return { command: null, args: {} };
  const command = parts[0].toUpperCase();
  if (command.includes("=") || !/^[A-Za-z]+$/.test(command)) fail("SYNTAX");
  const args = {};
  for (let i = 1; i < parts.length; i += 1) {
    const part = parts[i];
    if (!part.includes("=")) fail("SYNTAX");
    const at = part.indexOf("=");
    const key = part.slice(0, at).toLowerCase();
    const value = part.slice(at + 1);
    if (!key || Object.prototype.hasOwnProperty.call(args, key)) fail("SYNTAX");
    args[key] = value;
  }
  return { command, args };
}

function onlyKeys(args, allowed) {
  for (const key of Object.keys(args)) if (!allowed.includes(key)) fail("ARG");
}

function required(args, key) {
  if (!Object.prototype.hasOwnProperty.call(args, key)) fail("ARG");
  return args[key];
}

function optional(args, key, fallback) {
  return Object.prototype.hasOwnProperty.call(args, key) ? args[key] : fallback;
}

module.exports = { ID_RE, RULE_RE, LANGS, fail, parseInteger, validateId, parseLine, onlyKeys, required, optional };
