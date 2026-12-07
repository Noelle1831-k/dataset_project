'use strict';

// Statistical rollups use integer division only, preserving language parity.
function summarize(values) {
  const ordered = values.slice().sort((left, right) => left - right);
  const count = ordered.length;
  if (count === 0) {
    return { n: 0, best: 0, mean: 0, median: 0, p90: 0, spread: 0, outliers: 0 };
  }
  const best = ordered[0];
  let total = 0;
  for (const value of ordered) total += value;
  const mean = Math.floor(total / count);
  const middle = Math.floor(count / 2);
  const median = count % 2 === 0
    ? Math.floor((ordered[middle - 1] + ordered[middle]) / 2)
    : ordered[middle];
  const p90Index = Math.max(0, Math.floor((count * 90 + 99) / 100) - 1);
  const p90 = ordered[p90Index];
  const spread = ordered[count - 1] - best;
  const cutoff = median > best ? median + 2 * (median - best) : median;
  let outliers = 0;
  for (const value of ordered) if (value > cutoff) outliers += 1;
  return { n: count, best, mean, median, p90, spread, outliers };
}

function reportLines(car, registry) {
  const attempts = registry.attemptCount(car.id);
  const finishes = registry.statusCount(car.id, 'finished');
  const dnfs = registry.statusCount(car.id, 'dnf');
  const values = registry.allResults()
    .filter((row) => row.id === car.id && row.status === 'finished')
    .map((row) => row.time_ms);
  const stats = summarize(values);
  const head = `REPORT id=${car.id} name=${car.name} class=${car.klass} ` +
    `grip=${car.grip} power=${car.power} mass=${car.mass} ` +
    `durability=${car.durability} tunes=${car.tunes}`;
  const tail = `STATS id=${car.id} attempts=${attempts} finishes=${finishes} ` +
    `dnfs=${dnfs} best_ms=${stats.best} mean_ms=${stats.mean} ` +
    `median_ms=${stats.median} p90_ms=${stats.p90} spread_ms=${stats.spread} ` +
    `outliers=${stats.outliers}`;
  return [head, tail];
}

module.exports = { summarize, reportLines };
