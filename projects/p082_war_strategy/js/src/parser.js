const INT_PATTERN = /^-?[0-9]+$/;
const MAX_ABS = 1000000000;

function tokenize(line) {
  const stripped = line.trim();
  if (stripped === "") {
    return [];
  }
  return stripped.split(/\s+/);
}

function parseIntStrict(token) {
  if (!INT_PATTERN.test(token)) {
    return null;
  }
  const value = Number(token);
  if (!Number.isSafeInteger(value) || Math.abs(value) > MAX_ABS) {
    return null;
  }
  return value;
}

function error(code) {
  return "ERR " + code;
}

function ok(...parts) {
  return "OK " + parts.map((part) => String(part)).join(" ");
}

function argNumbers(tokens, count) {
  if (tokens.length !== count + 1) {
    return { values: null, code: "BAD_ARGC" };
  }
  const values = [];
  for (let index = 1; index <= count; index += 1) {
    const number = parseIntStrict(tokens[index]);
    if (number === null) {
      return { values: null, code: "BAD_INT" };
    }
    values.push(number);
  }
  return { values, code: null };
}

module.exports = { tokenize, parseIntStrict, argNumbers, error, ok };
