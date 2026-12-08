// Strict tokenizer and typed decoders shared by the JavaScript command loop.
const MAX_TOKENS = 12;

function parseLine(line) {
  const text = line.trim();
  if (!text) return { command: null, error: null };
  const parts = text.split(/\s+/);
  if (parts.length > MAX_TOKENS) return { command: null, error: "SYNTAX" };
  const verb = parts[0].toUpperCase();
  if (!/^[A-Z]+$/.test(verb)) return { command: null, error: "SYNTAX" };
  const args = {};
  for (let index = 1; index < parts.length; index += 1) {
    const token = parts[index];
    const at = token.indexOf("=");
    if (at <= 0 || at === token.length - 1) return { command: null, error: "SYNTAX" };
    const key = token.slice(0, at);
    const value = token.slice(at + 1);
    if (Object.prototype.hasOwnProperty.call(args, key)) {
      return { command: null, error: "SYNTAX" };
    }
    args[key] = value;
  }
  return { command: { verb, args, raw: text }, error: null };
}

function parseInteger(value, low, high) {
  if (typeof value !== "string" || !/^\d+$/.test(value) || value.length > 9) return null;
  const number = Number(value);
  if (!Number.isSafeInteger(number) || number < low || number > high) return null;
  return number;
}

function parseChoice(value, allowed) {
  if (typeof value !== "string") return null;
  const token = value.toUpperCase();
  const accepted = Array.isArray(allowed) ? allowed.includes(token)
    : Object.prototype.hasOwnProperty.call(allowed, token);
  return accepted ? token : null;
}

function validId(value) {
  if (typeof value !== "string" || value.length < 1 || value.length > 12) return null;
  if (!/^[A-Za-z0-9]+$/.test(value)) return null;
  return value.toUpperCase();
}

function requireKeys(args, required, optional = []) {
  const present = Object.keys(args);
  const allowed = new Set(required.concat(optional));
  return required.every((key) => present.includes(key)) && present.every((key) => allowed.has(key));
}

module.exports = { parseLine, parseInteger, parseChoice, validId, requireKeys };
