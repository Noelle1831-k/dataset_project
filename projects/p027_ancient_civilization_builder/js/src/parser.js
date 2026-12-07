const KINDS = ["HOUSE", "TEMPLE", "MARKET"];

function tokenizeLine(line) {
  const text = line.trim();
  if (text === "") {
    return [];
  }
  return text.split(/\s+/);
}

function parseInteger(token) {
  if (token === undefined || token === "") {
    return null;
  }
  let body = token;
  if (body[0] === "-" || body[0] === "+") {
    body = body.slice(1);
  }
  if (body === "") {
    return null;
  }
  for (let i = 0; i < body.length; i += 1) {
    const ch = body[i];
    if (ch < "0" || ch > "9") {
      return null;
    }
  }
  return parseInt(token, 10);
}

function parseUint(token, low, high) {
  const value = parseInteger(token);
  if (value === null) {
    return null;
  }
  if (value < low || value > high) {
    return null;
  }
  return value;
}

function validKind(token) {
  if (token === undefined) {
    return null;
  }
  const upper = token.toUpperCase();
  for (let i = 0; i < KINDS.length; i += 1) {
    if (KINDS[i] === upper) {
      return upper;
    }
  }
  return null;
}

module.exports = { KINDS, tokenizeLine, parseInteger, parseUint, validKind };
