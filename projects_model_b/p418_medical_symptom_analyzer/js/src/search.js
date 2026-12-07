"use strict";

const { conditionRisk, conditionBand } = require("./domain");

const TOP_K = 5;
const SORT_ORDERS = ["acuity_desc", "acuity_asc", "weight_desc", "id_asc"];

function scoreCondition(cond, query) {
  let matched = 0;
  for (let i = 0; i < cond.symptoms.length; i += 1) {
    if (query.has(cond.symptoms[i])) matched += 1;
  }
  if (matched === 0) return { score: 0, matched: 0 };
  const coverage = Math.floor((matched * 10000) / cond.symptoms.length);
  const relevance = Math.floor((matched * 10000) / query.size);
  const score = Math.floor((coverage * 3 + relevance * 2) / 5);
  return { score, matched };
}

function compareCid(left, right) {
  if (left < right) return -1;
  if (left > right) return 1;
  return 0;
}

function rankCandidates(registry, query) {
  const scored = [];
  registry.values().forEach((cond) => {
    const result = scoreCondition(cond, query);
    if (result.matched > 0) scored.push({ score: result.score, matched: result.matched, cond });
  });
  scored.sort((left, right) => {
    if (left.score !== right.score) return right.score - left.score;
    if (left.cond.acuity !== right.cond.acuity) return right.cond.acuity - left.cond.acuity;
    if (left.cond.weight !== right.cond.weight) return right.cond.weight - left.cond.weight;
    return compareCid(left.cond.cid, right.cond.cid);
  });
  return scored;
}

function analyze(registry, query) {
  const scored = rankCandidates(registry, query);
  const lines = [];
  let best = "NONE";
  let total = 0;
  scored.forEach((row, index) => {
    total += row.score;
    if (index < TOP_K) {
      lines.push(`DIAG ${row.cond.cid} ${row.cond.name} score=${row.score} `
        + `matched=${row.matched} acuity=${row.cond.acuity} weight=${row.cond.weight} `
        + `band=${conditionBand(row.cond)}`);
    }
    if (best === "NONE") best = row.cond.cid;
  });
  const count = scored.length;
  const mean = count > 0 ? Math.floor(total / count) : 0;
  lines.push(`SUMMARY candidates=${count} best=${best} mean_score=${mean}`);
  return lines;
}

function sortRows(rows, order) {
  rows.sort((left, right) => {
    if (order === "acuity_desc") {
      if (left.acuity !== right.acuity) return right.acuity - left.acuity;
      if (left.weight !== right.weight) return right.weight - left.weight;
    } else if (order === "acuity_asc") {
      if (left.acuity !== right.acuity) return left.acuity - right.acuity;
      if (left.weight !== right.weight) return right.weight - left.weight;
    } else if (order === "weight_desc") {
      if (left.weight !== right.weight) return right.weight - left.weight;
      if (left.acuity !== right.acuity) return right.acuity - left.acuity;
    }
    return compareCid(left.cid, right.cid);
  });
}

function filterConditions(registry, low, high, symptom, order) {
  const rows = registry.values().filter((cond) => (
    cond.acuity >= low && cond.acuity <= high
    && (symptom === "*" || cond.symptoms.indexOf(symptom) >= 0)
  ));
  sortRows(rows, order);
  const lines = [
    `FILTER count=${rows.length} lo=${low} hi=${high} sym=${symptom} order=${order}`,
  ];
  rows.forEach((cond) => {
    lines.push(`ROW ${cond.cid} ${cond.name} acuity=${cond.acuity} weight=${cond.weight} `
      + `syms=${cond.symptoms.length} risk=${conditionRisk(cond)}`);
  });
  return lines;
}

module.exports = { TOP_K, SORT_ORDERS, scoreCondition, rankCandidates, analyze, filterConditions };
