const INT_RE = /^[+-]?[0-9]+$/;
const INT_LIMIT = 1000000;

function parseInteger(token) {
  if (!INT_RE.test(token)) {
    return null;
  }
  const value = Number(token);
  if (!Number.isInteger(value) || Math.abs(value) > INT_LIMIT) {
    return null;
  }
  return value;
}

function tokenize(line) {
  const text = line.trim();
  if (text === "") {
    return [];
  }
  return text.split(/\s+/);
}

function parseInit(parts) {
  if (parts.length !== 4) {
    return null;
  }
  const rows = parseInteger(parts[1]);
  const cols = parseInteger(parts[2]);
  const target = parseInteger(parts[3]);
  if (rows === null || cols === null || target === null) {
    return null;
  }
  return { rows, cols, target };
}

function parseSet(parts) {
  if (parts.length !== 4) {
    return null;
  }
  const r = parseInteger(parts[1]);
  const c = parseInteger(parts[2]);
  const value = parseInteger(parts[3]);
  if (r === null || c === null || value === null) {
    return null;
  }
  return { r, c, value };
}

function parseStep(parts) {
  if (parts.length !== 3) {
    return null;
  }
  const r = parseInteger(parts[1]);
  const c = parseInteger(parts[2]);
  if (r === null || c === null) {
    return null;
  }
  return { r, c };
}

function parseQuery(parts) {
  if (parts.length !== 5) {
    return null;
  }
  const values = [];
  for (let index = 1; index < 5; index += 1) {
    const value = parseInteger(parts[index]);
    if (value === null) {
      return null;
    }
    values.push(value);
  }
  return values;
}

function parseTop(parts) {
  if (parts.length !== 2) {
    return null;
  }
  return parseInteger(parts[1]);
}

module.exports = {
  parseInteger,
  tokenize,
  parseInit,
  parseSet,
  parseStep,
  parseQuery,
  parseTop,
};
