"use strict";
class CliError extends Error {
  constructor(code) {
    super(code);
    this.code = code;
  }
}
function asInt(text) {
  if (typeof text !== "string") throw new CliError("ERR ARG");
  const body = (text[0] === "+" || text[0] === "-") ? text.slice(1) : text;
  if (body.length === 0 || !/^[0-9]+$/.test(body)) throw new CliError("ERR ARG");
  return parseInt(text, 10);
}
function parseFields(tokens) {
  const fields = {};
  for (const token of tokens) {
    const at = token.indexOf("=");
    if (at < 1 || at === token.length - 1) throw new CliError("ERR SYNTAX");
    const key = token.slice(0, at).toLowerCase();
    const value = token.slice(at + 1);
    if (Object.prototype.hasOwnProperty.call(fields, key)) throw new CliError("ERR SYNTAX");
    fields[key] = value;
  }
  return fields;
}
function parseLine(line) {
  const parts = line.trim().split(/\s+/).filter(Boolean);
  if (parts.length === 0) return { verb: null, fields: {} };
  return { verb: parts[0].toUpperCase(), fields: parseFields(parts.slice(1)) };
}
function requireFields(fields, names) {
  const allowed = new Set(names);
  for (const key of Object.keys(fields)) {
    if (!allowed.has(key)) throw new CliError("ERR ARG");
  }
  for (const name of names) {
    if (!Object.prototype.hasOwnProperty.call(fields, name)) throw new CliError("ERR ARG");
  }
}
module.exports = { CliError, asInt, parseFields, parseLine, requireFields };
