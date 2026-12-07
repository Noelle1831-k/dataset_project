// Domain records and deterministic basis-point risk calculation.
const LANGS = ["c", "cpp", "js", "py"];
const GRADES = ["LOW", "MEDIUM", "HIGH", "CRITICAL"];
const GRADE_RANK = { LOW: 0, MEDIUM: 1, HIGH: 2, CRITICAL: 3 };
const GRADE_BOUNDS = [[7500, "CRITICAL"], [5500, "HIGH"], [3000, "MEDIUM"]];

function validId(ident) {
  return typeof ident === "string" && /^[A-Za-z0-9_-]{1,32}$/.test(ident);
}

function computeRisk(loc, cyclo, depth, dup) {
  const dupRate = Math.floor((dup * 10000) / loc);
  let score = 100;
  score += Math.min(5000, (cyclo - 1) * 320);
  score += Math.min(2500, depth * 360);
  score += Math.min(1500, Math.floor((dupRate * 1500) / 10000));
  score += Math.min(1000, Math.floor(loc / 10) * 40);
  return Math.min(10000, score);
}

function gradeFor(risk) {
  for (const [floor, grade] of GRADE_BOUNDS) {
    if (risk >= floor) return grade;
  }
  return "LOW";
}

function buildSnippet(ident, lang, metrics, seq) {
  const risk = computeRisk(metrics.loc, metrics.cyclo,
    metrics.depth, metrics.dup);
  return { ident, lang, loc: metrics.loc, cyclo: metrics.cyclo,
    depth: metrics.depth, dup: metrics.dup, seq, risk, grade: gradeFor(risk) };
}

function revisedSnippet(current, changes) {
  const merged = { loc: current.loc, cyclo: current.cyclo,
    depth: current.depth, dup: current.dup, ...changes };
  return buildSnippet(current.ident, current.lang, merged, current.seq);
}

function snapshotOf(snippet) {
  return { ident: snippet.ident, lang: snippet.lang, loc: snippet.loc,
    cyclo: snippet.cyclo, depth: snippet.depth, dup: snippet.dup,
    seq: snippet.seq, risk: snippet.risk, grade: snippet.grade };
}

function fromSnapshot(data) {
  return buildSnippet(data.ident, data.lang, data, data.seq);
}

module.exports = { LANGS, GRADES, GRADE_RANK, validId, computeRisk,
  gradeFor, buildSnippet, revisedSnippet, snapshotOf, fromSnapshot };
