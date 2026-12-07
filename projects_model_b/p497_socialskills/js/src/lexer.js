// Lexical decoding and bounded integer validation for the line protocol.
const SKILLS = ["COMMUNICATION", "EMPATHY", "LISTENING", "RESILIENCE"];
const TRACKS = ["CAREER", "FRIENDS", "FAMILY"];
const COMMANDS = ["REGISTER", "PRACTICE", "GOAL", "REPORT", "FILTER", "LEADERBOARD", "ROLLBACK", "EXIT", "QUIT"];

function tokenize(line) {
  return line.trim().split(/\s+/).filter((token) => token.length > 0);
}

function commandOf(parts) {
  return parts.length > 0 ? parts[0].toUpperCase() : "";
}

function parseInteger(token, low, high) {
  if (typeof token !== "string" || !/^-?\d+$/.test(token)) return null;
  const value = Number(token);
  if (!Number.isSafeInteger(value) || value < low || value > high) return null;
  return value;
}

function parseWord(token) {
  if (typeof token !== "string" || token.length === 0 || token.length > 32) return null;
  return /^[A-Za-z0-9_-]+$/.test(token) ? token : null;
}

function parseSkill(token) {
  const value = String(token).toUpperCase();
  return SKILLS.includes(value) ? value : null;
}

function parseTrack(token) {
  const value = String(token).toUpperCase();
  return TRACKS.includes(value) ? value : null;
}

function expected(parts, count) {
  return Array.isArray(parts) && parts.length === count;
}

module.exports = { SKILLS, TRACKS, COMMANDS, tokenize, commandOf, parseInteger, parseWord, parseSkill, parseTrack, expected };
