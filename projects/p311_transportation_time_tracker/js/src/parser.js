const MODES = ["walk", "bike", "drive", "transit"];
const ID_MAX = 16;

function tokenize(line) {
  return line.trim().split(/\s+/).filter((part) => part.length > 0);
}

function parseId(tok) {
  if (tok === undefined || tok.length === 0 || tok.length > ID_MAX) {
    return ["ARGS", ""];
  }
  for (let i = 0; i < tok.length; i += 1) {
    const ch = tok[i];
    const upper = ch >= "A" && ch <= "Z";
    const lower = ch >= "a" && ch <= "z";
    const digit = ch >= "0" && ch <= "9";
    const ok = upper || lower || digit || ch === "_" || ch === "-";
    if (!ok) {
      return ["ARGS", ""];
    }
  }
  return [null, tok];
}

function parseInt10(tok, lo, hi) {
  if (tok === undefined || tok.length === 0) {
    return ["ARGS", 0];
  }
  let pos = 0;
  if (tok[0] === "-" || tok[0] === "+") {
    if (tok[0] === "-") {
      return ["RANGE", 0];
    }
    pos = 1;
  }
  if (pos >= tok.length) {
    return ["ARGS", 0];
  }
  let val = 0;
  while (pos < tok.length) {
    const ch = tok[pos];
    if (ch < "0" || ch > "9") {
      return ["ARGS", 0];
    }
    val = val * 10 + (ch.charCodeAt(0) - 48);
    if (val > hi) {
      return ["RANGE", 0];
    }
    pos += 1;
  }
  if (val < lo) {
    return ["RANGE", 0];
  }
  return [null, val];
}

function parseMode(tok) {
  for (let i = 0; i < MODES.length; i += 1) {
    if (tok === MODES[i]) {
      return [null, MODES[i]];
    }
  }
  return ["MODE", ""];
}

function modeOrAll(tok) {
  if (tok === "ALL") {
    return [null, "ALL"];
  }
  return parseMode(tok);
}

function cmdWord(tok) {
  if (tok === undefined) {
    return "";
  }
  let out = "";
  for (let i = 0; i < tok.length; i += 1) {
    const ch = tok[i];
    if (ch >= "a" && ch <= "z") {
      out += String.fromCharCode(ch.charCodeAt(0) - 32);
    } else {
      out += ch;
    }
  }
  return out;
}

module.exports = { MODES, tokenize, parseId, parseInt10, parseMode, modeOrAll, cmdWord };
