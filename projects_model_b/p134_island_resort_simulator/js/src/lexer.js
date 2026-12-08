"use strict";
const ID_RE = /^[A-Za-z0-9_-]{1,16}$/;
const NUM_RE = /^-?\d+$/;
const KIND_RE = /^(hotel|restaurant|sport|spa)$/;

function tokenize(line) {
  const parts = line.trim().split(/[\s]+/);
  if (!parts[0]) return { cmd: "", args: {}, err: null };
  const cmd = parts[0].toUpperCase();
  const args = Object.create(null);
  for (let i = 1; i < parts.length; i += 1) {
    const part = parts[i];
    const at = part.indexOf("=");
    if (at <= 0 || at === part.length - 1) return { cmd: "", args: {}, err: "SYNTAX" };
    const key = part.slice(0, at);
    if (args[key] !== undefined) return { cmd: "", args: {}, err: "SYNTAX" };
    args[key] = part.slice(at + 1);
  }
  return { cmd, args, err: null };
}

function parseInteger(value, low, high) {
  if (!NUM_RE.test(value)) return { value: null, err: "RANGE" };
  const number = Number(value);
  if (!Number.isInteger(number) || number < low || number > high) {
    return { value: null, err: "RANGE" };
  }
  return { value: number, err: null };
}

function parseId(value) {
  return ID_RE.test(value) ? { value, err: null } : { value: null, err: "ID" };
}

function parseKind(value) {
  return KIND_RE.test(value) ? { value, err: null } : { value: null, err: "KIND" };
}

function requireKeys(args, keys) {
  for (const key of keys) {
    if (args[key] === undefined) return "MISSING";
  }
  return null;
}

function onlyKeys(args, keys) {
  for (const key of Object.keys(args)) {
    if (!keys.includes(key)) return "ARG";
  }
  return null;
}

module.exports = { tokenize, parseInteger, parseId, parseKind, requireKeys, onlyKeys };
