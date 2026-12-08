"use strict";

const MAX_TOKEN = 32;

function isScalar(text) {
  if (!text || text.length > MAX_TOKEN) {
    return false;
  }
  return /^[A-Za-z0-9_-]+$/.test(text);
}

function parseLine(raw) {
  const text = raw.trim();
  if (!text) {
    return { ok: false, command: "", args: {}, code: "" };
  }
  const parts = text.split(/\s+/);
  const command = parts[0].toUpperCase();
  if (!/^[A-Z]+$/.test(command)) {
    return { ok: false, command: "", args: {}, code: "ERR SYNTAX" };
  }
  const args = {};
  for (let i = 1; i < parts.length; i += 1) {
    const token = parts[i];
    const eq = token.indexOf("=");
    if (eq <= 0 || eq === token.length - 1) {
      return { ok: false, command: "", args: {}, code: "ERR SYNTAX" };
    }
    const key = token.slice(0, eq);
    const value = token.slice(eq + 1);
    if (Object.prototype.hasOwnProperty.call(args, key)) {
      return { ok: false, command: "", args: {}, code: "ERR SYNTAX" };
    }
    args[key] = value;
  }
  return { ok: true, command, args, code: "" };
}

function requireInt(args, key, low, high) {
  if (!Object.prototype.hasOwnProperty.call(args, key)) {
    return { ok: false, value: 0, code: "ERR ARG " + key };
  }
  const raw = args[key];
  if (!/^-?\d+$/.test(raw)) {
    return { ok: false, value: 0, code: "ERR ARG " + key };
  }
  const value = parseInt(raw, 10);
  if (value < low || value > high) {
    return { ok: false, value: 0, code: "ERR RANGE " + key };
  }
  return { ok: true, value, code: "" };
}

function requireId(args, key) {
  const name = key || "id";
  if (!Object.prototype.hasOwnProperty.call(args, name)) {
    return { ok: false, value: "", code: "ERR ARG " + name };
  }
  if (!isScalar(args[name])) {
    return { ok: false, value: "", code: "ERR ARG " + name };
  }
  return { ok: true, value: args[name], code: "" };
}

function requireTrack(args, allowed) {
  if (!Object.prototype.hasOwnProperty.call(args, "track")) {
    return { ok: false, value: "", code: "ERR ARG track" };
  }
  if (allowed.indexOf(args.track) < 0) {
    return { ok: false, value: "", code: "ERR RANGE track" };
  }
  return { ok: true, value: args.track, code: "" };
}

function rejectUnknown(args, allowed) {
  const keys = Object.keys(args);
  for (let i = 0; i < keys.length; i += 1) {
    if (allowed.indexOf(keys[i]) < 0) {
      return keys[i];
    }
  }
  return undefined;
}

module.exports = { MAX_TOKEN, isScalar, parseLine, requireInt, requireId, requireTrack, rejectUnknown };
