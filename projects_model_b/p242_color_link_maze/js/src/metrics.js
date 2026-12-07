"use strict";

function evaluate(registry) {
  const groups = registry.components();
  const counts = registry.colorCounts();
  let complete = 0;
  let growth = 0;
  groups.forEach((group) => {
    const size = group.members.length;
    growth += size - 1;
    if (size >= 2 && counts[group.color] === size) complete += 1;
  });
  const score = registry.getLinks().length * 10 + growth * 5 + complete * 25;
  return { blocks: registry.getBlocks().length, links: registry.getLinks().length,
    groups: groups.length, complete: complete, score: score };
}

function rollup(registry) {
  const degrees = registry.degrees();
  const values = Object.keys(degrees).map((key) => degrees[key]).sort((a, b) => a - b);
  const total = values.reduce((sum, value) => sum + value, 0);
  const count = values.length;
  const meanBp = count > 0 ? Math.floor((total * 10000) / count) : 0;
  const median = count > 0 ? values[Math.floor((count - 1) / 2)] : 0;
  const outliers = values.filter((value) => value * 10000 > meanBp * 2).length;
  return { blocks: count, links: registry.getLinks().length, degreeSum: total,
    meanBp: meanBp, median: median, max: count > 0 ? values[count - 1] : 0,
    colors: Object.keys(registry.colorCounts()).length,
    groups: registry.components().length, outliers: outliers };
}

function renderEval(data) {
  return ["OK EVAL blocks=" + data.blocks + " links=" + data.links + " groups=" +
    data.groups + " complete=" + data.complete + " score=" + data.score];
}

function renderStats(data) {
  return ["OK QUERY STATS blocks=" + data.blocks + " links=" + data.links +
    " degree_sum=" + data.degreeSum + " mean_bp=" + data.meanBp + " median=" +
    data.median + " max=" + data.max + " colors=" + data.colors + " groups=" +
    data.groups + " outliers=" + data.outliers];
}

module.exports = { evaluate, rollup, renderEval, renderStats };
