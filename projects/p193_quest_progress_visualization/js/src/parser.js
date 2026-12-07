const MAX_ABS = 1000000000;

function tokenize(line) {
  const trimmed = line.trim();
  if (!trimmed) {
    return [];
  }
  return trimmed.split(/\s+/);
}

function parseNumber(text) {
  if (!/^[+-]?[0-9]+$/.test(text)) {
    return null;
  }
  const value = Number(text);
  if (!Number.isSafeInteger(value) || Math.abs(value) > MAX_ABS) {
    return null;
  }
  return value;
}

function numericArgs(tokens, count) {
  if (tokens.length !== count + 1) {
    return null;
  }
  const values = [];
  for (let i = 1; i < tokens.length; i += 1) {
    const value = parseNumber(tokens[i]);
    if (value === null) {
      return null;
    }
    values.push(value);
  }
  return values;
}

function parseView(tokens) {
  if (tokens.length < 2) {
    return null;
  }
  const mode = tokens[1].toLowerCase();
  if (mode === "all" || mode === "active" || mode === "done" || mode === "stats") {
    return tokens.length === 2 ? { mode, value: null } : null;
  }
  if (mode === "id") {
    if (tokens.length !== 3) {
      return null;
    }
    const qid = parseNumber(tokens[2]);
    return qid === null ? null : { mode, value: qid };
  }
  if (mode === "rank") {
    if (tokens.length !== 3) {
      return null;
    }
    const limit = parseNumber(tokens[2]);
    return limit === null || limit < 1 ? null : { mode, value: limit };
  }
  return null;
}

function within(value, low, high) {
  return value !== null && value >= low && value <= high;
}

module.exports = { tokenize, parseNumber, numericArgs, parseView, within };
