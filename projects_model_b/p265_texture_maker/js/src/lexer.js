class ProtocolError extends Error {
  constructor(code) {
    super(code);
    this.code = code;
  }
}

const ARITY = {
  CREATE: 4, BRUSH: 6, NOISE: 4, BLEND: 4,
  ROLLBACK: 2, REPORT: 1, LEADERBOARD: 2,
};

function tokenize(line) {
  const parts = line.trim().split(/\s+/);
  if (parts.length === 1 && parts[0] === "") return null;
  const cmd = parts[0].toUpperCase();
  if (cmd === "EXIT" || cmd === "QUIT") return { cmd, args: [] };
  if (!(cmd in ARITY)) throw new ProtocolError("UNKNOWN");
  if (parts.length - 1 !== ARITY[cmd]) throw new ProtocolError("SYNTAX");
  return { cmd, args: parts.slice(1) };
}

function validId(text) {
  return text.length >= 1 && text.length <= 8 && /^[A-Za-z0-9_]+$/.test(text);
}

function toInt(text, low, high) {
  if (!/^[+-]?\d+$/.test(text)) throw new ProtocolError("ARG");
  const value = Number.parseInt(text, 10);
  if (!Number.isSafeInteger(value) || value < low || value > high) {
    throw new ProtocolError("ARG");
  }
  return value;
}

function decodeId(text) {
  if (!validId(text)) throw new ProtocolError("ARG");
  return text;
}

module.exports = { ProtocolError, tokenize, decodeId, toInt, validId };
