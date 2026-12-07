const { MAX_PLAYS } = require("./store");

function truncDiv(num, den) {
  if (den === 0) {
    return 0;
  }
  if (num < 0) {
    return -Math.floor(-num / den);
  }
  return Math.floor(num / den);
}

function medianOf(sortedPoints) {
  const n = sortedPoints.length;
  if (n === 0) {
    return 0;
  }
  const mid = Math.floor(n / 2);
  if (n % 2 === 1) {
    return sortedPoints[mid];
  }
  return truncDiv(sortedPoints[mid - 1] + sortedPoints[mid], 2);
}

function gradeOf(evalScore, count) {
  if (count === 0) {
    return "N";
  }
  if (evalScore >= 500) {
    return "S";
  }
  if (evalScore >= 300) {
    return "A";
  }
  if (evalScore >= 100) {
    return "B";
  }
  if (evalScore >= 0) {
    return "C";
  }
  return "D";
}

function aggregate(store) {
  const count = store.count();
  let total = 0;
  let riskTotal = 0;
  let low = 0;
  let high = 0;
  let first = true;
  const points = [];
  for (const play of store.plays) {
    const value = play.points;
    points.push(value);
    total += value;
    riskTotal += play.risk;
    if (first) {
      low = value;
      high = value;
      first = false;
      continue;
    }
    if (value < low) {
      low = value;
    }
    if (value > high) {
      high = value;
    }
  }
  points.sort((a, b) => a - b);
  const mean = count > 0 ? truncDiv(total, count) : 0;
  const evalScore = total * 5 - riskTotal * 2 + count * 10;
  return {
    count: count,
    sum: total,
    mean: mean,
    median: medianOf(points),
    min: low,
    max: high,
    risk: riskTotal,
    evalScore: evalScore,
    grade: gradeOf(evalScore, count),
  };
}

function doStats(store) {
  const agg = aggregate(store);
  const head = "ST " + agg.count + " " + agg.sum + " " + agg.mean + " "
    + agg.median + " " + agg.min + " " + agg.max + " " + agg.risk + " "
    + agg.evalScore + " " + agg.grade;
  const config = "CFG " + store.name + " " + store.target + " "
    + store.maxTurns + " " + store.turnSeq + " "
    + (MAX_PLAYS - store.count());
  return [head, config];
}

module.exports = { truncDiv, medianOf, gradeOf, aggregate, doStats };
