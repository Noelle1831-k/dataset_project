"use strict";
// Tokenizer and primitive decoders for the ticket protocol.
const COMMANDS = new Set(["REGISTER", "UPDATE", "REMOVE", "ROLLBACK", "FILTER", "LEADERBOARD", "INSPECT", "EXIT", "QUIT"]);
const CATEGORIES = new Set(["billing", "technical", "account", "feature", "other"]);
const STATUSES = new Set(["OPEN", "WORKING", "ESCALATED", "RESOLVED", "CLOSED"]);

function parseLine(line) {
  const tokens = line.trim().split(/\s+/).filter(Boolean);
  if (tokens.length === 0) return { command: null, pairs: null, error: "EMPTY" };
  const command = tokens[0].toUpperCase();
  if (!COMMANDS.has(command)) return { command, pairs: null, error: "COMMAND" };
  const pairs = {};
  for (const token of tokens.slice(1)) {
    const at = token.indexOf("=");
    if (at < 0) return { command, pairs: null, error: "SYNTAX" };
    const key = token.slice(0, at);
    const value = token.slice(at + 1);
    if (!key || !value || Object.prototype.hasOwnProperty.call(pairs, key.toLowerCase())) {
      return { command, pairs: null, error: "SYNTAX" };
    }
    pairs[key.toLowerCase()] = value;
  }
  return { command, pairs, error: null };
}

function decodeInt(raw) {
  if (typeof raw !== "string" || !/^\d+$/.test(raw) || raw.length > 9) return null;
  return parseInt(raw, 10);
}

function validCode(raw, limit) {
  return typeof raw === "string" && raw.length >= 1 && raw.length <= limit &&
    /^[A-Za-z0-9_-]+$/.test(raw);
}

function validId(raw) { return validCode(raw, 12); }
function validAgent(raw) { return validCode(raw, 10) ? raw : null; }

function validPriority(raw) {
  const value = decodeInt(raw);
  return value !== null && value >= 1 && value <= 5 ? value : null;
}

function validCategory(raw) { return CATEGORIES.has(raw) ? raw : null; }
function validStatus(raw) { return STATUSES.has(raw) ? raw : null; }

module.exports = { COMMANDS, CATEGORIES, STATUSES, parseLine, decodeInt,
  validCode, validId, validAgent, validPriority, validCategory, validStatus };
