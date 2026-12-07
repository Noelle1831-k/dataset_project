// Integer statistical rollups and deterministic report rendering.
const { countStatuses } = require("./registry");

function summarize(values) {
  const ordered = values.slice().sort((left, right) => left - right);
  const count = ordered.length;
  if (count === 0) {
    return { count: 0, total: 0, mean: 0, median: 0, p90: 0 };
  }
  let total = 0;
  for (const value of ordered) total += value;
  const mean = Math.floor(total / count);
  let median = 0;
  if (count % 2 === 1) {
    median = ordered[Math.floor(count / 2)];
  } else {
    const left = ordered[count / 2 - 1];
    const right = ordered[count / 2];
    median = Math.floor((left + right) / 2);
  }
  const p90Index = Math.floor((9 * count + 9) / 10) - 1;
  return { count, total, mean, median, p90: ordered[p90Index] };
}

function chooseTop(units) {
  let top = "NONE";
  let bestScore = -1;
  for (const unit of units) {
    if (unit.score > bestScore || (unit.score === bestScore && unit.ident < top)) {
      top = unit.ident;
      bestScore = unit.score;
    }
  }
  return top;
}

function reportLines(repo) {
  const units = Array.from(repo.units.values());
  const stats = summarize(units.map((unit) => unit.score));
  const counts = countStatuses(repo);
  let sorties = 0;
  for (const unit of units) sorties += unit.sorties;
  const top = chooseTop(units);
  return [`REPORT units=${stats.count} active=${counts.ACTIVE} damaged=${counts.DAMAGED} down=${counts.DOWN} total_score=${stats.total} mean=${stats.mean} median=${stats.median} p90=${stats.p90} sorties=${sorties} ops=${repo.operations} top=${top}`];
}

module.exports = { summarize, reportLines, chooseTop };
