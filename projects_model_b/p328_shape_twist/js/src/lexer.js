/* Strict line lexer and scalar decoders shared by the command router. */
const INT_MIN = -2147483648;
const INT_MAX = 2147483647;

function tokenize(line) {
  const text = line.trim();
  return text.length === 0 ? [] : text.split(/\s+/);
}

function decodePairs(tokens) {
  const pairs = {};
  for (const token of tokens) {
    const at = token.indexOf("=");
    if (at <= 0 || at === token.length - 1) {
      return null;
    }
    const key = token.slice(0, at);
    const value = token.slice(at + 1);
    if (key !== key.toLowerCase() || Object.prototype.hasOwnProperty.call(pairs, key)) {
      return null;
    }
    pairs[key] = value;
  }
  return pairs;
}

function parseInteger(value, low, high) {
  if (!/^-?[0-9]+$/.test(value)) {
    return null;
  }
  const number = Number(value);
  if (!Number.isSafeInteger(number) || number < INT_MIN || number > INT_MAX) {
    return null;
  }
  return number < low || number > high ? null : number;
}

function parseId(value) {
  return /^[A-Z0-9_]{1,12}$/.test(value) ? value : null;
}

module.exports = { tokenize, decodePairs, parseInteger, parseId };
