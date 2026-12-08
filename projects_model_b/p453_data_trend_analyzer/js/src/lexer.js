// Strict line tokenization and scalar decoding for the trend CLI.

const MAX_TOKENS = 8;
const MAX_ID = 32;
const MAX_LABEL = 40;
const PERIOD_MIN = 1;
const PERIOD_MAX = 1000000000;
const VALUE_MIN = -1000000000;
const VALUE_MAX = 1000000000;
const WINDOW_MAX = 64;
const TOPK_MIN = 1;
const TOPK_MAX = 20;

function parseIntStrict(text, low, high) {
  if (typeof text !== "string" || !/^-?\d+$/.test(text)) return null;
  const body = text[0] === "-" ? text.slice(1) : text;
  if (body.length > 1 && body[0] === "0") return null;
  if (text === "-0") return null;
  const value = Number(text);
  if (!Number.isSafeInteger(value)) return null;
  if (value < low || value > high) return null;
  return value;
}

function validName(text) {
  if (!text || text.length > MAX_ID) return false;
  return /^[A-Za-z0-9_.:-]+$/.test(text);
}

function validLabel(text) {
  if (!text || text.length > MAX_LABEL) return false;
  return /^[A-Za-z0-9_.:/+\-_]+$/.test(text);
}

function tokenize(line) {
  const trimmed = line.trim();
  if (!trimmed) return [];
  const parts = trimmed.split(/\s+/);
  if (parts.length > MAX_TOKENS) return null;
  parts[0] = parts[0].toUpperCase();
  return parts;
}

function commandArity(command) {
  const table = {
    REGISTER: [3, 3],
    APPEND: [4, 4],
    REMOVE: [2, 3],
    TREND: [2, 3],
    RANK: [2, 3],
    REPORT: [2, 2],
    ROLLBACK: [2, 2],
    EXIT: [1, 1],
    QUIT: [1, 1],
  };
  return Object.prototype.hasOwnProperty.call(table, command)
    ? table[command] : undefined;
}

function checkShape(tokens) {
  if (tokens === null) return "ERR SYNTAX";
  if (tokens.length === 0) return null;
  const shape = commandArity(tokens[0]);
  if (shape === undefined) return "ERR CMD";
  if (tokens.length < shape[0] || tokens.length > shape[1]) return "ERR SYNTAX";
  return null;
}

module.exports = {
  MAX_TOKENS,
  PERIOD_MIN,
  PERIOD_MAX,
  VALUE_MIN,
  VALUE_MAX,
  WINDOW_MAX,
  TOPK_MIN,
  TOPK_MAX,
  parseIntStrict,
  validName,
  validLabel,
  tokenize,
  checkShape,
};
