const DESTINATIONS = ["LOCAL", "EXTERNAL", "CLOUD"];
const FREQUENCIES = ["DAILY", "WEEKLY", "MONTHLY"];
const UPDATE_FIELDS = ["NAME", "DEST", "FREQ", "PRIORITY", "SIZE"];

function parseLine(line) {
  const text = line.trim();
  if (text.length === 0) {
    return null;
  }
  const parts = text.split(/\s+/);
  return { cmd: parts[0].toUpperCase(), args: parts.slice(1) };
}

function parseIntToken(text, low, high) {
  if (!/^[+-]?\d+$/.test(text)) {
    return { value: null, err: "ERR SYNTAX" };
  }
  const value = Number(text);
  if (!Number.isSafeInteger(value) || value < low || value > high) {
    return { value: null, err: "ERR RANGE" };
  }
  return { value: value, err: null };
}

function parseEnum(text, allowed) {
  const upper = text.toUpperCase();
  if (!allowed.includes(upper)) {
    return { value: null, err: "ERR RANGE" };
  }
  return { value: upper, err: null };
}

function parseName(text) {
  if (text.length < 1 || text.length > 24) {
    return { value: null, err: "ERR RANGE" };
  }
  return { value: text, err: null };
}

function requireArgs(args, count) {
  if (args.length !== count) {
    return "ERR SYNTAX";
  }
  return null;
}

module.exports = {
  DESTINATIONS, FREQUENCIES, UPDATE_FIELDS, parseLine,
  parseIntToken, parseEnum, parseName, requireArgs
};
