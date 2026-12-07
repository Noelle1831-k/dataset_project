// Line tokenizer and strict integer validation helpers.
const ERR_UNKNOWN = "ERR UNKNOWN_CMD";
const ERR_ARGS = "ERR ARGS";
const ERR_NUM = "ERR NUM";
const ERR_NOT_FOUND = "ERR NOT_FOUND";
const ERR_NO_INIT = "ERR NO_INIT";

function tokenize(line) {
  const trimmed = line.trim();
  if (trimmed.length === 0) {
    return [];
  }
  return trimmed.split(/\s+/);
}

function isBlank(line) {
  return line.trim().length === 0;
}

function parseInt10(text) {
  if (text === undefined || text === null) {
    return null;
  }
  let start = 0;
  if (text[0] === "+" || text[0] === "-") {
    start = 1;
    if (text.length === 1) {
      return null;
    }
  }
  for (let i = start; i < text.length; i += 1) {
    const code = text.charCodeAt(i);
    if (code < 48 || code > 57) {
      return null;
    }
  }
  const value = Number.parseInt(text, 10);
  if (!Number.isSafeInteger(value)) {
    return null;
  }
  return value;
}

function requireRange(text, low, high) {
  const value = parseInt10(text);
  if (value === null) {
    return null;
  }
  if (value < low || value > high) {
    return null;
  }
  return value;
}

function parseName(text) {
  if (text === undefined || text.length < 1 || text.length > 24) {
    return null;
  }
  for (let i = 0; i < text.length; i += 1) {
    const code = text.charCodeAt(i);
    if (code < 33 || code > 126) {
      return null;
    }
  }
  return text;
}

function splitHead(tokens) {
  if (tokens.length === 0) {
    return { cmd: "", args: [] };
  }
  return { cmd: tokens[0].toUpperCase(), args: tokens.slice(1) };
}

module.exports = {
  ERR_UNKNOWN,
  ERR_ARGS,
  ERR_NUM,
  ERR_NOT_FOUND,
  ERR_NO_INIT,
  tokenize,
  isBlank,
  parseInt10,
  requireRange,
  parseName,
  splitHead,
};
