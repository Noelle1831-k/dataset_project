// Line tokenizer and primitive value validation.
const MAX_AMOUNT = 1000000000;
const MAX_ID = 24;

function tokenize(line) {
  const parts = line.trim().split(/\s+/);
  if (parts.length === 0 || parts[0] === "") return null;
  return { command: parts[0].toUpperCase(), args: parts.slice(1) };
}

function parseInteger(text, low, high) {
  if (!text || text[0] === "+" || !/^[0-9]+$/.test(text)) return undefined;
  const value = parseInt(text, 10);
  if (!Number.isSafeInteger(value) || value < low || value > high) return undefined;
  return value;
}

function validIdentifier(text, limit = MAX_ID) {
  if (!text || text.length > limit) return false;
  return /^[A-Za-z0-9_-]+$/.test(text);
}

function validLabel(text, limit = 24) {
  return validIdentifier(text, limit);
}

function normalizeKind(text) {
  const kind = text.toLowerCase();
  return kind === "income" || kind === "expense" ? kind : undefined;
}

function commandArity(command, count) {
  const expected = {
    ACCOUNT: 2, RECORD: 5, UPDATE: 3, REMOVE: 1, FILTER: 4, ROLLBACK: 1,
  };
  if (command === "REPORT") return count === 1 || count === 2;
  return expected[command] === count;
}

module.exports = {
  MAX_AMOUNT, tokenize, parseInteger, validIdentifier, validLabel,
  normalizeKind, commandArity,
};
