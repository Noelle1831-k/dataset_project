/* Portable line tokenizer and strict argument decoding. */
const MAX_NAME = 16;

function tokenize(raw) {
  return raw.trim().split(/\s+/).filter((token) => token.length > 0);
}

function commandOf(tokens) {
  return tokens.length ? tokens[0].toUpperCase() : "";
}

function isAlpha(ch) {
  return (ch >= "a" && ch <= "z") || (ch >= "A" && ch <= "Z");
}

function isDigit(ch) {
  return ch >= "0" && ch <= "9";
}

function validName(text, limit = MAX_NAME) {
  if (!text || text.length > limit || !isAlpha(text[0])) return false;
  for (let i = 1; i < text.length; i += 1) {
    const ch = text[i];
    if (!(isAlpha(ch) || isDigit(ch) || ch === "_")) return false;
  }
  return true;
}

function parseInteger(text, low, high) {
  if (text === undefined || text === null || !/^-?\d+$/.test(text)) return null;
  const value = Number(text);
  if (!Number.isSafeInteger(value) || value < low || value > high) return null;
  return value;
}

function collectArgs(tokens, allowed) {
  const args = {};
  const keys = new Set(allowed);
  for (let i = 1; i < tokens.length; i += 1) {
    const token = tokens[i];
    const split = token.indexOf("=");
    if (split <= 0 || split !== token.lastIndexOf("=") ||
        split === token.length - 1) return null;
    const key = token.slice(0, split);
    const value = token.slice(split + 1);
    if (!keys.has(key) || Object.prototype.hasOwnProperty.call(args, key)) {
      return null;
    }
    args[key] = value;
  }
  return args;
}

function missingKey(args, required) {
  for (const key of required) {
    if (!Object.prototype.hasOwnProperty.call(args, key)) return key;
  }
  return null;
}

module.exports = {
  MAX_NAME, tokenize, commandOf, isAlpha, isDigit, validName,
  parseInteger, collectArgs, missingKey,
};
