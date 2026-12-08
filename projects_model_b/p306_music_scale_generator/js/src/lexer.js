"use strict";

class CommandError extends Error {
  constructor(code) {
    super(code);
    this.code = code;
  }
}

function hasKey(object, key) {
  return Object.prototype.hasOwnProperty.call(object, key);
}

function tokenize(line) {
  const parts = line.trim().split(/\s+/);
  if (parts.length === 0 || parts[0] === "") {
    throw new CommandError("EMPTY");
  }
  const verb = parts[0].toUpperCase();
  if (verb.includes("=")) {
    throw new CommandError("SYNTAX");
  }
  const params = Object.create(null);
  for (let index = 1; index < parts.length; index += 1) {
    const part = parts[index];
    const splitAt = part.indexOf("=");
    if (splitAt < 0) {
      throw new CommandError("SYNTAX");
    }
    const key = part.slice(0, splitAt).toLowerCase();
    const value = part.slice(splitAt + 1);
    if (!key || !value || hasKey(params, key)) {
      throw new CommandError("SYNTAX");
    }
    params[key] = value;
  }
  return { verb, params };
}

function requireKeys(params, allowed, required = []) {
  for (const key of Object.keys(params)) {
    if (!allowed.includes(key)) {
      throw new CommandError("ARG");
    }
  }
  for (const key of required) {
    if (!hasKey(params, key)) {
      throw new CommandError("ARG");
    }
  }
}

function textArg(params, key, fallback = undefined) {
  if (!hasKey(params, key)) {
    if (fallback === undefined) {
      throw new CommandError("ARG");
    }
    return fallback;
  }
  const value = params[key];
  if (!value) {
    throw new CommandError("ARG");
  }
  return value;
}

function intArg(params, key, fallback = undefined) {
  if (!hasKey(params, key)) {
    if (fallback === undefined) {
      throw new CommandError("ARG");
    }
    return fallback;
  }
  const token = params[key];
  if (!/^-?[0-9]+$/.test(token)) {
    throw new CommandError("ARG");
  }
  return parseInt(token, 10);
}

function boundedInt(params, key, minimum, maximum, fallback = undefined) {
  const value = intArg(params, key, fallback);
  if (value < minimum || value > maximum) {
    throw new CommandError("RANGE");
  }
  return value;
}

function idArg(params, key = "id") {
  const value = textArg(params, key);
  if (value.length > 24 || !/^[A-Za-z0-9_]+$/.test(value)) {
    throw new CommandError("ARG");
  }
  return value;
}

function lowerArg(params, key) {
  const value = textArg(params, key).toLowerCase();
  if (/[^\x00-\x7F]/.test(value)) {
    throw new CommandError("ARG");
  }
  return value;
}

module.exports = {
  CommandError,
  tokenize,
  requireKeys,
  textArg,
  intArg,
  boundedInt,
  idArg,
  lowerArg
};
