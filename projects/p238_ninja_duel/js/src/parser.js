const STANCES = ["wind", "water", "fire", "shadow"];
const INT_LIMIT = 1000000000;

function tokenize(line) {
  const parts = [];
  let cur = "";
  for (let i = 0; i < line.length; i += 1) {
    const ch = line[i];
    if (ch === " " || ch === "\t" || ch === "\r") {
      if (cur !== "") {
        parts.push(cur);
        cur = "";
      }
    } else {
      cur += ch;
    }
  }
  if (cur !== "") {
    parts.push(cur);
  }
  return parts;
}

function parseIntStrict(tok) {
  if (tok === "" || tok.length > 12) {
    return null;
  }
  let i = 0;
  let neg = false;
  if (tok[0] === "-") {
    neg = true;
    i = 1;
  }
  if (i >= tok.length) {
    return null;
  }
  let val = 0;
  while (i < tok.length) {
    const ch = tok[i];
    if (ch < "0" || ch > "9") {
      return null;
    }
    val = val * 10 + (ch.charCodeAt(0) - 48);
    if (val > INT_LIMIT) {
      return null;
    }
    i += 1;
  }
  return neg ? -val : val;
}

function parseDuel(tok, count) {
  if (tok === "" || tok.length > 12) {
    return null;
  }
  let body = tok;
  if (tok[0] === "d") {
    body = tok.slice(1);
    if (body === "" || body[0] === "-") {
      return null;
    }
  }
  const idx = parseIntStrict(body);
  if (idx === null || idx < 0 || idx >= count) {
    return null;
  }
  return idx;
}

function parseStance(tok) {
  for (let i = 0; i < STANCES.length; i += 1) {
    if (STANCES[i] === tok) {
      return STANCES[i];
    }
  }
  return null;
}

function validId(tok) {
  if (tok.length < 1 || tok.length > 16) {
    return false;
  }
  for (let i = 0; i < tok.length; i += 1) {
    const ch = tok[i];
    let ok = (ch >= "a" && ch <= "z") || (ch >= "A" && ch <= "Z");
    ok = ok || (ch >= "0" && ch <= "9");
    if (!ok) {
      return false;
    }
  }
  return true;
}

module.exports = { STANCES, tokenize, parseIntStrict, parseDuel, parseStance, validId };
