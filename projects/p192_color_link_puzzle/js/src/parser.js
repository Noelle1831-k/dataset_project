const INT_RE = /^[+-]?\d+$/;

function tokenize(raw) {
  const text = raw.trim();
  if (!text) {
    return null;
  }
  return text.split(/\s+/);
}

function parse_int(token) {
  if (!INT_RE.test(token)) {
    return null;
  }
  const value = Number(token);
  if (!Number.isSafeInteger(value)) {
    return null;
  }
  return value;
}

function is_color(value) {
  return value !== null && value >= 1 && value <= 9;
}

function fail(code) {
  return "ERR " + code;
}

function has_args(tokens, count) {
  return tokens.length - 1 === count;
}

function parse_numbers(tokens, count) {
  const values = [];
  for (let i = 1; i <= count; i += 1) {
    const value = parse_int(tokens[i]);
    if (value === null) {
      return null;
    }
    values.push(value);
  }
  return values;
}

module.exports = { tokenize, parse_int, is_color, fail, has_args, parse_numbers };
