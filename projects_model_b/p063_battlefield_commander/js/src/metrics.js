"use strict";

const { squadScore } = require("./domain");
const { rankSquads } = require("./search");

function medianValue(values) {
  const count = values.length;
  if (count === 0) return 0;
  const ordered = values.slice().sort((a, b) => a - b);
  if (count % 2 === 1) return ordered[Math.floor(count / 2)];
  return Math.floor((ordered[count / 2 - 1] + ordered[count / 2]) / 2);
}

function evaluateMetrics(state, squads) {
  const count = squads.length;
  const strengths = squads.map((squad) => squad.strength);
  const scores = squads.map((squad) => squadScore(squad));
  const total = strengths.reduce((acc, value) => acc + value, 0);
  const top = count > 0 ? rankSquads(squads, "score")[0] : undefined;
  return { squads: count, sectors: new Set(squads.map((squad) => squad.sector)).size,
    total_strength: total, mean_strength: count ? Math.floor(total / count) : 0,
    median_strength: medianValue(strengths),
    min_strength: count ? Math.min(...strengths) : 0,
    max_strength: count ? Math.max(...strengths) : 0,
    avg_score: count ? Math.floor(scores.reduce((acc, value) => acc + value, 0) / count) : 0,
    top_id: top === undefined ? "-" : top.sid,
    top_score: top === undefined ? 0 : squadScore(top),
    battles: state.battles, wins: state.wins, losses: state.losses };
}

function formatSquad(squad) {
  return `SQUAD id=${squad.sid} type=${squad.unit} strength=${squad.strength} ` +
    `sector=${squad.sector} stance=${squad.stance} score=${squadScore(squad)}`;
}

function formatReport(summary) {
  const fields = ["squads", "sectors", "total_strength", "mean_strength", "median_strength",
    "min_strength", "max_strength", "avg_score", "top_id", "top_score", "battles",
    "wins", "losses"];
  return "OK REPORT " + fields.map((key) => `${key}=${summary[key]}`).join(" ");
}

module.exports = { medianValue, evaluateMetrics, formatSquad, formatReport };
