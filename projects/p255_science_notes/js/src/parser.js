function parseLine(line) {
  const tokens = line.trim().split(/\s+/).filter(Boolean);
  if (tokens.length === 0) {
    return { command: "", args: [] };
  }
  return { command: tokens[0].toUpperCase(), args: tokens.slice(1) };
}

function parseInteger(text) {
  if (text === undefined || !/^[+-]?\d+$/.test(text)) {
    return null;
  }
  return Number(text);
}

function validKey(text) {
  if (!text || text.length > 32) {
    return false;
  }
  for (const ch of text) {
    if (!/[A-Za-z0-9_-]/.test(ch)) {
      return false;
    }
  }
  return true;
}

function scoreArg(text) {
  const value = parseInteger(text);
  if (value === null) {
    return { value: null, error: "ERR BAD_INT" };
  }
  if (value < 0 || value > 1000) {
    return { value: null, error: "ERR RANGE" };
  }
  return { value, error: null };
}

function textArg(tokens, start) {
  if (tokens.length <= start) {
    return "-";
  }
  return tokens.slice(start).join(" ");
}

module.exports = { parseLine, parseInteger, validKey, scoreArg, textArg };
