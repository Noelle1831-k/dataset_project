// Integer aggregate calculations and canonical output formatting.

function evaluateMetrics(heroes) {
  const scores = heroes.map((hero) => hero.score).sort((left, right) => left - right);
  const count = scores.length;
  let total = 0;
  for (const score of scores) {
    total += score;
  }
  const mean = Math.floor(total / count);
  const middle = Math.floor(count / 2);
  const median = count % 2 === 1
    ? scores[middle]
    : Math.floor((scores[middle - 1] + scores[middle]) / 2);
  const p90 = scores[Math.floor((count - 1) * 9 / 10)];
  let deviationTotal = 0;
  for (const score of scores) {
    deviationTotal += Math.abs(score - mean);
  }
  const mad = Math.floor(deviationTotal / count);
  let outliers = 0;
  for (const score of scores) {
    if (score > mean + 2 * mad) {
      outliers += 1;
    }
  }
  return {
    n: count, sum: total, mean, median, p90, mad, outliers,
    min: scores[0], max: scores[count - 1],
  };
}

function renderHero(hero) {
  return "HERO id=" + hero.id + " class=" + hero["class"] + " status=" + hero.status
    + " hp=" + hero.hp + " score=" + hero.score;
}

function renderRank(index, hero) {
  return "RANK " + index + " id=" + hero.id + " class=" + hero["class"]
    + " score=" + hero.score + " gold=" + hero.gold + " hp=" + hero.hp;
}

function renderReport(hero) {
  return "REPORT id=" + hero.id + " class=" + hero["class"] + " status=" + hero.status
    + " hp=" + hero.hp + " max_hp=" + hero.max_hp + " atk=" + hero.atk
    + " def=" + hero.def + " gold=" + hero.gold + " floor=" + hero.floor
    + " turns=" + hero.turns + " kills=" + hero.kills + " score=" + hero.score;
}

function renderStats(stats) {
  return "STATS n=" + stats.n + " sum=" + stats.sum + " mean=" + stats.mean
    + " median=" + stats.median + " p90=" + stats.p90 + " mad=" + stats.mad
    + " outliers=" + stats.outliers + " min=" + stats.min + " max=" + stats.max;
}

module.exports = { evaluateMetrics, renderHero, renderRank, renderReport, renderStats };
