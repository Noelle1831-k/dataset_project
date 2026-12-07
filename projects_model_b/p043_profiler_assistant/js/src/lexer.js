"use strict";

const MAX_LINE = 2048;
const FIELD_BOUNDS = {
  cpu: [0, 1000000], mem: [0, 1000000],
  io: [0, 1000000], calls: [1, 100000],
};
const FILTER_FIELDS = ["cpu", "mem", "io", "calls"];
const LEADERBOARD_FIELDS = ["cpu", "mem", "io", "calls", "total"];

class LexError extends Error {
  constructor(code) {
    super(code);
    this.code = code;
  }
}

function tokenize(raw) {
  const text = raw.endsWith("\r") ? raw.slice(0, -1) : raw;
  if (text.length > MAX_LINE) throw new LexError("SYNTAX");
  const trimmed = text.trim();
  if (!trimmed) return null;
  return trimmed.split(/\s+/);
}

function parseInteger(text, low, high) {
  const negative = text.startsWith("-");
  const digits = negative ? text.slice(1) : text;
  if (!digits || !/^[0-9]+$/.test(digits)) throw new LexError("ARG");
  if (digits.length > 9) throw new LexError("RANGE");
  const value = Number(digits) * (negative ? -1 : 1);
  if (value < low || value > high) throw new LexError("RANGE");
  return value;
}

function parseId(text) {
  if (!/^[A-Za-z0-9_-]{1,16}$/.test(text)) throw new LexError("ARG");
  return text;
}

function decodeFields(tokens) {
  if (tokens.length === 0) throw new LexError("SYNTAX");
  const fields = Object.create(null);
  for (const token of tokens) {
    const parts = token.split("=");
    if (parts.length !== 2 || !parts[0]) throw new LexError("SYNTAX");
    if (Object.prototype.hasOwnProperty.call(fields, parts[0])) {
      throw new LexError("SYNTAX");
    }
    fields[parts[0]] = parts[1];
  }
  return fields;
}

function expectKeys(fields, required, optional = []) {
  for (const key of required) {
    if (!Object.prototype.hasOwnProperty.call(fields, key)) {
      throw new LexError("SYNTAX");
    }
  }
  const allowed = new Set(required.concat(optional));
  for (const key of Object.keys(fields)) {
    if (!allowed.has(key)) throw new LexError("ARG");
  }
}

function metric(fields, key) {
  const [low, high] = FIELD_BOUNDS[key];
  return parseInteger(fields[key], low, high);
}

function parseRegister(fields) {
  expectKeys(fields, ["id", "cpu", "mem", "io", "calls"]);
  return {
    id: parseId(fields.id), cpu: metric(fields, "cpu"),
    mem: metric(fields, "mem"), io: metric(fields, "io"),
    calls: metric(fields, "calls"),
  };
}

function parseFilter(fields) {
  expectKeys(fields, ["field", "min", "max"], ["sort", "top"]);
  const field = fields.field;
  if (!FILTER_FIELDS.includes(field)) throw new LexError("ARG");
  const [low, high] = FIELD_BOUNDS[field];
  const minimum = parseInteger(fields.min, low, high);
  const maximum = parseInteger(fields.max, low, high);
  if (minimum > maximum) throw new LexError("RANGE");
  const sort = fields.sort === undefined ? "id" : fields.sort;
  if (sort !== "id" && !FILTER_FIELDS.includes(sort)) throw new LexError("ARG");
  const top = fields.top === undefined ? 0 : parseInteger(fields.top, 1, 100);
  return { field, min: minimum, max: maximum, sort, top };
}

function parseRequest(raw) {
  const tokens = tokenize(raw);
  if (tokens === null) return null;
  const verb = tokens[0];
  const rest = tokens.slice(1);
  if (verb === "EXIT" || verb === "QUIT") {
    if (rest.length) throw new LexError("SYNTAX");
    return { verb, args: {} };
  }
  if (!["REGISTER", "UPDATE", "REMOVE", "ROLLBACK", "FILTER",
       "LEADERBOARD", "REPORT"].includes(verb)) throw new LexError("UNKNOWN");
  if (verb === "REPORT" && rest.length === 0) return { verb, args: {} };
  if (verb === "ROLLBACK" && rest.length === 0) {
    return { verb, args: { steps: 1 } };
  }
  const fields = decodeFields(rest);
  if (verb === "REGISTER") return { verb, args: parseRegister(fields) };
  if (verb === "UPDATE") {
    expectKeys(fields, ["id", "field", "value"]);
    const field = fields.field;
    if (!FILTER_FIELDS.includes(field)) throw new LexError("ARG");
    const [low, high] = FIELD_BOUNDS[field];
    return {
      verb,
      args: { id: parseId(fields.id), field,
        value: parseInteger(fields.value, low, high) },
    };
  }
  if (verb === "REMOVE") {
    expectKeys(fields, ["id"]);
    return { verb, args: { id: parseId(fields.id) } };
  }
  if (verb === "ROLLBACK") {
    expectKeys(fields, [], ["steps"]);
    const steps = fields.steps === undefined ? 1 : parseInteger(fields.steps, 1, 1000);
    return { verb, args: { steps } };
  }
  if (verb === "FILTER") return { verb, args: parseFilter(fields) };
  if (verb === "LEADERBOARD") {
    expectKeys(fields, ["metric", "top"]);
    if (!LEADERBOARD_FIELDS.includes(fields.metric)) throw new LexError("ARG");
    return {
      verb,
      args: { metric: fields.metric, top: parseInteger(fields.top, 1, 100) },
    };
  }
  expectKeys(fields, [], ["id"]);
  return { verb, args: fields.id === undefined ? {} : { id: parseId(fields.id) } };
}

module.exports = { LexError, parseRequest, FIELD_BOUNDS, FILTER_FIELDS, LEADERBOARD_FIELDS };
