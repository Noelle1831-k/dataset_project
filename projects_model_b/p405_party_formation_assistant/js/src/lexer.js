// Line tokenizer: strict key=value decoding and int validation.
const ROLES = ["TANK", "HEALER", "DPS", "SUPPORT"];
const INT_MIN = -2147483648;
const INT_MAX = 2147483647;

function isDigit(ch) {
  return ch >= "0" && ch <= "9";
}

function isAlpha(ch) {
  return (ch >= "a" && ch <= "z") || (ch >= "A" && ch <= "Z");
}

function decodeInt(raw) {
  if (raw === undefined || raw === null || raw === "") {
    return { ok: false, value: 0 };
  }
  const body = raw[0] === "-" ? raw.slice(1) : raw;
  if (body === "" || body.length > 11) {
    return { ok: false, value: 0 };
  }
  for (let i = 0; i < body.length; i += 1) {
    if (!isDigit(body[i])) {
      return { ok: false, value: 0 };
    }
  }
  const value = parseInt(raw, 10);
  if (!Number.isInteger(value) || value < INT_MIN || value > INT_MAX) {
    return { ok: false, value: 0 };
  }
  return { ok: true, value };
}

function validId(raw) {
  if (raw === undefined || raw === null || raw.length < 1 || raw.length > 16) {
    return false;
  }
  for (let i = 0; i < raw.length; i += 1) {
    const ch = raw[i];
    if (isDigit(ch) || isAlpha(ch) || ch === "_") {
      continue;
    }
    return false;
  }
  return true;
}

function splitTokens(text) {
  return text.split(/\s+/).filter((tok) => tok !== "");
}

function parseTokens(tokens) {
  if (tokens.length === 0) {
    return { cmd: "", args: {}, error: null };
  }
  const cmd = tokens[0];
  if (cmd.indexOf("=") >= 0) {
    return { cmd: "", args: {}, error: "ERR SYNTAX bare command expected" };
  }
  const args = Object.create(null);
  for (let i = 1; i < tokens.length; i += 1) {
    const tok = tokens[i];
    const split = tok.indexOf("=");
    if (split < 0) {
      return { cmd: "", args: {}, error: `ERR SYNTAX arg=${tok}` };
    }
    const key = tok.slice(0, split);
    const raw = tok.slice(split + 1);
    if (key === "" || raw === "") {
      return { cmd: "", args: {}, error: `ERR SYNTAX arg=${tok}` };
    }
    if (args[key] !== undefined) {
      return { cmd: "", args: {}, error: `ERR SYNTAX dup_key=${key}` };
    }
    args[key] = raw;
  }
  return { cmd, args, error: null };
}

function parseLine(text) {
  return parseTokens(splitTokens(text));
}

function checkKeys(args, allowed) {
  const keys = Object.keys(args);
  for (let i = 0; i < keys.length; i += 1) {
    if (!allowed.includes(keys[i])) {
      return { ok: false, extra: keys[i] };
    }
  }
  return { ok: true, extra: "" };
}

function intArg(args, key) {
  if (args[key] === undefined) {
    return { ok: false, value: 0 };
  }
  return decodeInt(args[key]);
}

function roleArg(args) {
  const role = args.role;
  if (role === undefined || !ROLES.includes(role)) {
    return { ok: false, role: "" };
  }
  return { ok: true, role };
}

module.exports = { ROLES, INT_MIN, INT_MAX, decodeInt, validId, splitTokens, parseTokens, parseLine, checkKeys, intArg, roleArg };
