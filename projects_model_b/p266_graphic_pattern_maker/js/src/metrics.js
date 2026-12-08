"use strict";

const { HIGH_SCORE, LOW_OPACITY } = require("./domain");

function mean(values) {
  if (values.length === 0) return 0;
  const total = values.reduce((sum, value) => sum + value, 0);
  return Math.floor(total / values.length);
}

function median(values) {
  if (values.length === 0) return 0;
  const ordered = values.slice().sort((left, right) => left - right);
  const middle = Math.floor(ordered.length / 2);
  return ordered.length % 2 === 1 ? ordered[middle] : Math.floor((ordered[middle - 1] + ordered[middle]) / 2);
}

function p90(values) {
  if (values.length === 0) return 0;
  const ordered = values.slice().sort((left, right) => left - right);
  return ordered[Math.max(0, Math.floor((9 * ordered.length + 9) / 10) - 1)];
}

function reportLines(patterns) {
  const total = patterns.length;
  if (total === 0) {
    return ["REPORT total=0",
      "REPORT scale_mean=0 scale_median=0 opacity_mean=0 opacity_p90=0 score_mean=0 high_impact=0 low_opacity=0",
      "REPORT top_motif=none"];
  }
  const scales = patterns.map((pattern) => pattern.scale);
  const opacities = patterns.map((pattern) => pattern.opacity);
  const scores = patterns.map((pattern) => pattern.score);
  const high = patterns.filter((pattern) => pattern.score >= HIGH_SCORE).length;
  const low = patterns.filter((pattern) => pattern.opacity < LOW_OPACITY).length;
  const motifs = {};
  for (const pattern of patterns) motifs[pattern.motif] = (motifs[pattern.motif] || 0) + 1;
  const topMotif = Object.keys(motifs).sort((a, b) => motifs[b] - motifs[a] || (a < b ? -1 : a > b ? 1 : 0))[0];
  const body = `scale_mean=${mean(scales)} scale_median=${median(scales)} opacity_mean=${mean(opacities)} ` +
    `opacity_p90=${p90(opacities)} score_mean=${mean(scores)} high_impact=${high} low_opacity=${low}`;
  return [`REPORT total=${total}`, `REPORT ${body}`, `REPORT top_motif=${topMotif}`];
}

function renderItem(pattern) {
  return `ITEM id=${pattern.pid} motif=${pattern.motif} scale=${pattern.scale} ` +
    `rotation=${pattern.rotation} opacity=${pattern.opacity} blend=${pattern.blend} ` +
    `tiles=${pattern.tiles} rev=${pattern.rev} score=${pattern.score}`;
}

module.exports = { reportLines, renderItem };
