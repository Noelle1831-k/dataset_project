const TYPES = ["HOTEL", "RESTAURANT", "WATER", "SPA", "ANY"];

function tokenize(line) {
  return line.trim().split(/\s+/).filter((part) => part.length > 0);
}

function parseIntStrict(tok, lo, hi) {
  if (tok === undefined || tok === null || tok === "") {
    return null;
  }
  let start = 0;
  if (tok[0] === "+" || tok[0] === "-") {
    start = 1;
  }
  if (start === tok.length) {
    return null;
  }
  for (let i = start; i < tok.length; i += 1) {
    if (tok[i] < "0" || tok[i] > "9") {
      return null;
    }
  }
  const value = Number(tok);
  if (!Number.isSafeInteger(value) || value < lo || value > hi) {
    return null;
  }
  return value;
}

function parseType(tok) {
  return TYPES.slice(0, 4).includes(tok) ? tok : null;
}

function parsePref(tok) {
  return TYPES.includes(tok) ? tok : null;
}

function commandOf(tok) {
  const names = ["INIT", "BUILD", "GUEST", "STEP", "UNDO", "REPORT", "RANK", "QUIT"];
  return names.includes(tok) ? tok : null;
}

function arity(tokens, exact) {
  return tokens.length === exact;
}

module.exports = { TYPES, tokenize, parseIntStrict, parseType, parsePref, commandOf, arity };
