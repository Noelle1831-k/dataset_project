const MAX_INT = 2147483647;

function parseUint(text, maximum = MAX_INT) {
  if (typeof text !== "string" || text.length === 0 || text.length > 12) {
    return undefined;
  }
  for (const ch of text) {
    if (ch < "0" || ch > "9") {
      return undefined;
    }
  }
  const value = Number(text);
  if (!Number.isSafeInteger(value) || value < 0 || value > maximum) {
    return undefined;
  }
  return value;
}

function parseId(text) {
  if (typeof text !== "string" || !/^[A-Za-z0-9_-]{1,16}$/.test(text)) {
    return undefined;
  }
  return text;
}

function parseLang(text) {
  if (typeof text !== "string" || !/^[A-Z]{2}$/.test(text)) {
    return undefined;
  }
  return text;
}

function hasKey(object, key) {
  return Object.prototype.hasOwnProperty.call(object, key);
}

function parseLine(text) {
  const stripped = text.trim();
  if (stripped.length === 0) {
    return { command: "", args: {}, error: null };
  }
  const tokens = stripped.split(/\s+/);
  const command = tokens[0];
  const args = {};
  for (let i = 1; i < tokens.length; i += 1) {
    const token = tokens[i];
    if (!token.includes("=")) {
      return { command, args: {}, error: "SYNTAX" };
    }
    const pieces = token.split("=");
    if (pieces.length !== 2) {
      return { command, args: {}, error: "SYNTAX" };
    }
    const key = pieces[0].toLowerCase();
    const value = pieces[1];
    if (key.length === 0 || value.length === 0) {
      return { command, args: {}, error: "ARG" };
    }
    if (hasKey(args, key)) {
      return { command, args: {}, error: "ARG" };
    }
    args[key] = value;
  }
  return { command, args, error: null };
}

function requireKeys(args, required) {
  for (const key of required) {
    if (!hasKey(args, key)) {
      return "ARG";
    }
  }
  return null;
}

function rejectExtra(args, allowed) {
  const permitted = new Set(allowed);
  for (const key of Object.keys(args)) {
    if (!permitted.has(key)) {
      return "ARG";
    }
  }
  return null;
}

module.exports = { parseUint, parseId, parseLang, parseLine, requireKeys, rejectExtra };
