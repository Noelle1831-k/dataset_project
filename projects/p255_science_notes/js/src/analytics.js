function summarize(store) {
  const summary = { count: 0, total: 0, maximum: 0, marked: 0 };
  for (const note of Object.values(store.notes)) {
    summary.total += note.score;
    summary.marked += note.marked;
    summary.count += 1;
    if (note.score > summary.maximum) {
      summary.maximum = note.score;
    }
  }
  return summary;
}

function scoreBand(score) {
  if (score >= 900) {
    return "high";
  }
  if (score >= 500) {
    return "medium";
  }
  return "low";
}

function buildStats(store) {
  const summary = summarize(store);
  const count = summary.count;
  let average = 0;
  if (count !== 0) {
    average = Math.floor(summary.total / count);
  }
  return `STATS notes=${count} books=${Object.keys(store.books).length} marked=${summary.marked} avg=${average} max=${summary.maximum}`;
}

module.exports = { summarize, scoreBand, buildStats };
