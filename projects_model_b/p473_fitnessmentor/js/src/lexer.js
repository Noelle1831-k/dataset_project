// Tokenizer and bounded primitive decoders for the line protocol.
class ParseError extends Error {
  constructor(code) {
    super(code);
    this.code = code;
  }
}

function isTokenChar(ch) {
  return (ch >= "a" && ch <= "z") || (ch >= "A" && ch <= "Z")
    || (ch >= "0" && ch <= "9") || ch === "_" || ch === "-";
}

function tokenize(line) {
  const text = line.trim();
  if (text === "" || text.startsWith("#")) {
    return { command: "", args: Object.create(null) };
  }
  const parts = text.split(/\s+/);
  const command = parts[0].toUpperCase();
  const args = Object.create(null);
  for (let index = 1; index < parts.length; index += 1) {
    const token = parts[index];
    if (token.split("=").length !== 2) {
      throw new ParseError("SYNTAX");
    }
    const pieces = token.split("=");
    const key = pieces[0];
    const value = pieces[1];
    if (key === "" || value === "" || key in args) {
      throw new ParseError("SYNTAX");
    }
    if (!Array.from(key).every(isTokenChar)) {
      throw new ParseError("SYNTAX");
    }
    args[key] = value;
  }
  return { command, args };
}

function requireKeys(args, required, allowed) {
  const names = Object.keys(args);
  const wanted = new Set(required);
  const permitted = allowed === undefined ? wanted : new Set(allowed);
  for (const key of names) {
    if (!permitted.has(key)) {
      throw new ParseError("ARGS");
    }
  }
  for (const key of wanted) {
    if (!(key in args)) {
      throw new ParseError("ARGS");
    }
  }
}

function asInt(args, key, low, high) {
  const value = args[key];
  if (typeof value !== "string" || !/^-?\d+$/.test(value)) {
    throw new ParseError("ARGS");
  }
  const number = Number(value);
  if (!Number.isInteger(number) || number < low || number > high) {
    throw new ParseError("ARGS");
  }
  return number;
}

function asChoice(args, key, choices) {
  const value = args[key];
  if (!choices.includes(value)) {
    throw new ParseError("ARGS");
  }
  return value;
}

function asId(args, key, maximum = 32) {
  const value = args[key];
  if (typeof value !== "string" || value.length === 0 || value.length > maximum) {
    throw new ParseError("ARGS");
  }
  if (!Array.from(value).every(isTokenChar)) {
    throw new ParseError("ARGS");
  }
  return value;
}

module.exports = { ParseError, tokenize, requireKeys, asInt, asChoice, asId };
