'use strict';

/** Parse key=value protocol lines into structured, recoverable results. */
function parseCommand(line) {
  const tokens = line.trim().split(/\s+/);
  const command = tokens[0].toUpperCase();
  const values = {};
  for (let index = 1; index < tokens.length; index += 1) {
    const token = tokens[index];
    const equals = token.indexOf('=');
    if (equals <= 0 || equals !== token.lastIndexOf('=') || equals === token.length - 1) {
      return { ok: false, error: 'SYNTAX' };
    }
    const key = token.slice(0, equals);
    const raw = token.slice(equals + 1);
    if (key !== key.toLowerCase() || Object.prototype.hasOwnProperty.call(values, key)) {
      return { ok: false, error: 'SYNTAX' };
    }
    values[key] = raw;
  }
  return { ok: true, command, values };
}

/** Enforce a command's field vocabulary. */
function requireFields(values, required, optional) {
  const allowed = new Set(required.concat(optional || []));
  for (const key of Object.keys(values)) {
    if (!allowed.has(key)) return { ok: false, error: 'ARG' };
  }
  for (const key of required) {
    if (!Object.prototype.hasOwnProperty.call(values, key)) {
      return { ok: false, error: 'ARG' };
    }
  }
  return { ok: true };
}

/** Parse strict signed base-10 text within an inclusive range. */
function parseInteger(raw, low, high) {
  if (!/^-?[0-9]+$/.test(raw)) return { ok: false, error: 'TYPE' };
  const value = Number(raw);
  if (!Number.isSafeInteger(value)) return { ok: false, error: 'TYPE' };
  if (value < low || value > high) return { ok: false, error: 'RANGE' };
  return { ok: true, value };
}

module.exports = { parseCommand, requireFields, parseInteger };
