"use strict";

const LANGS = ["PY", "JS", "CPP", "C"];
const CLASSES = ["LINEAR", "LOGLINEAR", "QUADRATIC", "CUBIC", "EXPONENTIAL"];
const FIELDS = ["time", "space", "loops", "depth"];
const VERDICTS = ["OPTIMAL", "GOOD", "FAIR", "POOR", "CRITICAL"];

const LIMITS = {
  id: [1, 99999],
  time: [1, 2000000000],
  space: [0, 1000000000],
  loops: [0, 12],
  depth: [0, 32],
};

const CLASS_EDGES = [
  [1024, "LINEAR"],
  [32768, "LOGLINEAR"],
  [262144, "QUADRATIC"],
  [2097152, "CUBIC"],
];

function classify(ops) {
  for (const [edge, name] of CLASS_EDGES) {
    if (ops <= edge) return name;
  }
  return "EXPONENTIAL";
}

function penalties(record) {
  const penTime = Math.min(4000, Math.floor((record.time * 4000) / (record.time + 4096)));
  const penSpace = Math.min(3000, Math.floor((record.space * 3000) / (record.space + 2048)));
  const penLoops = Math.min(1200, record.loops * 150);
  const penDepth = Math.min(1200, record.depth * 75);
  return [penTime, penSpace, penLoops, penDepth];
}

function efficiency(record) {
  const total = penalties(record).reduce((acc, value) => acc + value, 0);
  const score = 10000 - total;
  return score > 0 ? score : 0;
}

function verdict(score) {
  if (score >= 8500) return "OPTIMAL";
  if (score >= 6500) return "GOOD";
  if (score >= 4000) return "FAIR";
  if (score > 0) return "POOR";
  return "CRITICAL";
}

function createRecord(rid, lang, time, space, loops, depth, seq) {
  return { rid, lang, time, space, loops, depth, seq };
}

function cloneRecord(record) {
  if (record === null || record === undefined) return null;
  return createRecord(record.rid, record.lang, record.time, record.space,
    record.loops, record.depth, record.seq);
}

function totalUnits(record) {
  return record.time + record.space;
}

module.exports = {
  LANGS,
  CLASSES,
  FIELDS,
  VERDICTS,
  LIMITS,
  classify,
  penalties,
  efficiency,
  verdict,
  createRecord,
  cloneRecord,
  totalUnits,
};
