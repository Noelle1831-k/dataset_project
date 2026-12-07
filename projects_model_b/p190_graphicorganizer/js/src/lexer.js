// Line protocol tokenizer and strict typed decoders.
class CliError extends Error {
  constructor(code) {
    super(code);
    this.code = code;
  }
}

function decodeInt(text, low, high) {
  if (typeof text !== "string" || !/^-?[0-9]+$/.test(text)) {
    throw new CliError("ARG");
  }
  const value = parseInt(text, 10);
  if (!Number.isSafeInteger(value) || value < low || value > high) {
    throw new CliError("ARG");
  }
  return value;
}

function decodeWord(text, label) {
  if (typeof text !== "string" || !/^[A-Za-z0-9_.-]+$/.test(text) || text.length > 24) {
    throw new CliError("ARG");
  }
  if (label === "id" && text.length > 16) throw new CliError("ARG");
  return text;
}

function parseLine(line) {
  const stripped = line.trim();
  if (stripped.length === 0) return null;
  const parts = stripped.split(/\s+/);
  const command = parts[0].toUpperCase();
  if (!/^[A-Z]+$/.test(command)) throw new CliError("SYNTAX");
  const fields = {};
  for (const part of parts.slice(1)) {
    if (part.split("=").length !== 2) throw new CliError("SYNTAX");
    const split = part.indexOf("=");
    const key = part.slice(0, split).toLowerCase();
    const value = part.slice(split + 1);
    if (!key || value.length === 0) throw new CliError("SYNTAX");
    if (Object.prototype.hasOwnProperty.call(fields, key)) throw new CliError("SYNTAX");
    fields[key] = value;
  }
  return { command, fields };
}

function requireFields(fields, allowed, required) {
  for (const key of Object.keys(fields)) {
    if (!allowed.includes(key)) throw new CliError("ARG");
  }
  for (const key of required || []) {
    if (!Object.prototype.hasOwnProperty.call(fields, key)) throw new CliError("ARG");
  }
  return fields;
}

module.exports = { CliError, decodeInt, decodeWord, parseLine, requireFields };
