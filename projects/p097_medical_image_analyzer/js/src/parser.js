// Tokenization, strict integer parsing and shared numeric helpers.
const MODALITIES = ["CT", "MRI", "XR", "US"];
const FIELDS = ["area", "contrast", "margin", "count"];
const TIERS = [
  [8000, "CRITICAL"],
  [6000, "HIGH"],
  [4000, "MODERATE"],
  [2000, "LOW"],
  [0, "MINIMAL"],
];
const AREA_MIN = 1;
const AREA_MAX = 100000;
const BP_MIN = 0;
const BP_MAX = 10000;
const COUNT_MIN = 1;
const COUNT_MAX = 50;
const AGE_MIN = 0;
const AGE_MAX = 120;

function parseInteger(tok) {
  if (tok === undefined || tok === null || tok === "") {
    return null;
  }
  let body = tok;
  if (tok[0] === "+" || tok[0] === "-") {
    body = tok.slice(1);
  }
  if (body.length === 0) {
    return null;
  }
  for (let i = 0; i < body.length; i++) {
    const code = body.charCodeAt(i);
    if (code < 48 || code > 57) {
      return null;
    }
  }
  return Number(tok);
}

function clamp(value, low, high) {
  if (value < low) {
    return low;
  } else if (value > high) {
    return high;
  }
  return value;
}

function tierOf(sevBp) {
  for (let i = 0; i < TIERS.length; i++) {
    if (sevBp >= TIERS[i][0]) {
      return TIERS[i][1];
    }
  }
  return "MINIMAL";
}

function severityBp(area, contrast, margin, count) {
  const base = area * 3 + contrast * 2 + margin * 4;
  const unit = Math.floor(base / 10);
  let scaled = unit;
  if (count > 1) {
    scaled = unit * count;
  }
  return clamp(scaled, 0, BP_MAX);
}

function isMalignant(area, contrast, margin) {
  if (contrast >= 7000 && margin <= 2500 && area >= 500) {
    return 1;
  }
  return 0;
}

function tokenize(line) {
  const out = [];
  let cur = "";
  for (let i = 0; i < line.length; i++) {
    const ch = line[i];
    if (ch === " " || ch === "\t" || ch === "\r" || ch === "\n" || ch === "\v" || ch === "\f") {
      if (cur !== "") {
        out.push(cur);
        cur = "";
      }
    } else if (ch !== "\u0000") {
      cur += ch;
    }
  }
  if (cur !== "") {
    out.push(cur);
  }
  return out;
}

module.exports = {
  MODALITIES, FIELDS, TIERS, AREA_MIN, AREA_MAX, BP_MIN, BP_MAX,
  COUNT_MIN, COUNT_MAX, AGE_MIN, AGE_MAX,
  parseInteger, clamp, tierOf, severityBp, isMalignant, tokenize,
};
