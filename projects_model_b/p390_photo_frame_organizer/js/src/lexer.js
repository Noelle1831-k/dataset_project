// Whitespace tokenization, argument scanning, and typed decoders.

class ParseError extends Error {
  constructor(code) {
    super(code);
    this.code = code;
  }
}

function splitLine(line) {
  return line.trim().split(/\s+/);
}

function readCommand(tokens) {
  if (tokens.length === 0) throw new ParseError("SYNTAX");
  const command = tokens[0].toLowerCase();
  if (!/^[a-z]+$/.test(command)) throw new ParseError("SYNTAX");
  return command;
}

function readPairs(tokens) {
  const pairs = Object.create(null);
  for (let index = 1; index < tokens.length; index += 1) {
    const token = tokens[index];
    const pieces = token.split("=");
    if (pieces.length !== 2) throw new ParseError("SYNTAX");
    const key = pieces[0].toLowerCase();
    if (!/^[a-z0-9_]+$/.test(key) || Object.prototype.hasOwnProperty.call(pairs, key)) {
      throw new ParseError("SYNTAX");
    }
    pairs[key] = pieces[1].toLowerCase();
  }
  return pairs;
}

function rejectUnknown(pairs, allowed) {
  for (const key of Object.keys(pairs)) {
    if (!allowed.includes(key)) throw new ParseError("ARG");
  }
}

function decodeInt(value, low, high) {
  if (value === undefined || value.length === 0 || value.length > 9) {
    throw new ParseError("ARG");
  }
  if (!/^[0-9]+$/.test(value)) throw new ParseError("ARG");
  const number = parseInt(value, 10);
  if (number < low || number > high) throw new ParseError("ARG");
  return number;
}

function decodeToken(value, maximum) {
  if (value === undefined || value.length === 0 || value.length > maximum) {
    throw new ParseError("ARG");
  }
  if (!/^[a-z0-9_-]+$/.test(value)) throw new ParseError("ARG");
  return value;
}

module.exports = { ParseError, splitLine, readCommand, readPairs, rejectUnknown,
  decodeInt, decodeToken };
