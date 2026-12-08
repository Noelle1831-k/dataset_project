"use strict";

function createError(code) {
  const error = new Error(code);
  error.code = code;
  return error;
}

function lexLine(line) {
  const text = line.trim();
  if (!text) {
    return { verb: "", args: {} };
  }
  const parts = text.split(/\s+/);
  if (!/^[A-Za-z]+$/.test(parts[0])) {
    throw createError("SYNTAX");
  }
  const args = {};
  for (let index = 1; index < parts.length; index += 1) {
    const item = parts[index];
    const split = item.indexOf("=");
    if (split <= 0 || split === item.length - 1) {
      throw createError("SYNTAX");
    }
    const key = item.slice(0, split);
    const value = item.slice(split + 1);
    if (!/^[a-z][a-z0-9_]*$/.test(key) || !value) {
      throw createError("SYNTAX");
    }
    if (Object.prototype.hasOwnProperty.call(args, key)) {
      throw createError("SYNTAX");
    }
    args[key] = value;
  }
  return { verb: parts[0].toUpperCase(), args };
}

function parseInteger(text) {
  if (text.length === 0 || text.length > 18 || !/^-[0-9]+$|^[0-9]+$/.test(text)) {
    throw createError("ARG");
  }
  return Number(text);
}

function decodeInt(args, key, options = {}) {
  const required = options.required === true;
  if (!Object.prototype.hasOwnProperty.call(args, key)) {
    if (required) {
      throw createError("ARG");
    }
    return options.def === undefined ? 0 : options.def;
  }
  const low = options.low === undefined ? 0 : options.low;
  const high = options.high === undefined ? 1000000 : options.high;
  const value = parseInteger(args[key]);
  if (value < low || value > high) {
    throw createError("ARG");
  }
  return value;
}

function decodeChoice(args, key, choices, options = {}) {
  if (!Object.prototype.hasOwnProperty.call(args, key)) {
    if (options.required === false) {
      return options.def === undefined ? null : options.def;
    }
    throw createError("ARG");
  }
  const value = args[key];
  if (!choices.includes(value)) {
    throw createError("ARG");
  }
  return value;
}

function decodeIdent(args, key, options = {}) {
  if (!Object.prototype.hasOwnProperty.call(args, key)) {
    if (options.required === true) {
      throw createError("ARG");
    }
    return options.def === undefined ? "" : options.def;
  }
  const value = args[key];
  if (!/^[A-Za-z0-9_-]{1,24}$/.test(value)) {
    throw createError("ARG");
  }
  return value;
}

function ensureKeys(args, allowed) {
  const keys = Object.keys(args);
  for (let index = 0; index < keys.length; index += 1) {
    if (!allowed.includes(keys[index])) {
      throw createError("SYNTAX");
    }
  }
}

module.exports = {
  createError, lexLine, parseInteger, decodeInt, decodeChoice,
  decodeIdent, ensureKeys,
};
