/* Integer statistical rollups and canonical result rendering. */
const { collaboratorsText } = require("./domain");

function lowerMedian(values) {
  if (values.length === 0) return 0;
  const ordered = values.slice().sort((a, b) => a - b);
  return ordered[Math.floor((ordered.length - 1) / 2)];
}

function nearestRankP90(values) {
  if (values.length === 0) return 0;
  const ordered = values.slice().sort((a, b) => a - b);
  const rank = Math.floor((9 * ordered.length + 9) / 10);
  return ordered[rank - 1];
}

function evaluateSummary(notes, deleted) {
  const values = notes.map((note) => note.words);
  let total = 0;
  for (const value of values) total += value;
  const count = values.length;
  const mean = count === 0 ? 0 : Math.floor(total / count);
  return { active: count, deleted,
    owners: new Set(notes.map((note) => note.owner)).size,
    totalWords: total, mean, median: lowerMedian(values),
    p90: nearestRankP90(values) };
}

function formatStats(notes, deleted) {
  const data = evaluateSummary(notes, deleted);
  return `STATS active=${data.active} deleted=${data.deleted} ` +
    `owners=${data.owners} total_words=${data.totalWords} mean=${data.mean} ` +
    `median=${data.median} p90=${data.p90}`;
}

function formatNote(note) {
  return `NOTE id=${note.noteId} owner=${note.owner} tag=${note.tag} ` +
    `words=${note.words} version=${note.version} ` +
    `collaborators=${collaboratorsText(note)} status=${note.status}`;
}

function formatHistory(revision) {
  return `HISTORY version=${revision.version} words=${revision.words} ` +
    `tag=${revision.tag} owner=${revision.owner} actor=${revision.actor} ` +
    `action=${revision.action}`;
}

function formatFilter(count) {
  return `FILTER count=${count}`;
}

function formatRanks(rows, limit) {
  const lines = [];
  rows.slice(0, limit).forEach((row, index) => {
    lines.push(`RANK rank=${index + 1} owner=${row.owner} ` +
      `notes=${row.notes} words=${row.words}`);
  });
  return lines;
}

module.exports = { lowerMedian, nearestRankP90, evaluateSummary,
  formatStats, formatNote, formatHistory, formatFilter, formatRanks };
