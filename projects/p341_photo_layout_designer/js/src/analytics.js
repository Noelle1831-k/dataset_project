// Aggregate layout statistics with exact integer arithmetic.

function areaList(state) {
  const areas = [];
  const tiles = state.allTiles();
  for (let i = 0; i < tiles.length; i += 1) {
    areas.push(tiles[i].w * tiles[i].h);
  }
  let i = 1;
  while (i < areas.length) {
    const key = areas[i];
    let j = i - 1;
    while (j >= 0 && areas[j] > key) {
      areas[j + 1] = areas[j];
      j -= 1;
    }
    areas[j + 1] = key;
    i += 1;
  }
  return areas;
}

function medianLower(areas) {
  if (areas.length === 0) {
    return 0;
  }
  return areas[Math.floor((areas.length - 1) / 2)];
}

function coverageBp(totalArea, cw, ch) {
  const canvas = cw * ch;
  if (canvas <= 0) {
    return 0;
  }
  return Math.floor((totalArea * 10000) / canvas);
}

function statsLine(state) {
  const areas = areaList(state);
  const count = areas.length;
  if (count === 0) {
    return "STATS 0 0 0 0 0 0 0";
  }
  let total = 0;
  for (let i = 0; i < areas.length; i += 1) {
    total += areas[i];
  }
  const mean = Math.floor(total / count);
  const median = medianLower(areas);
  const biggest = areas[count - 1];
  const smallest = areas[0];
  const cov = coverageBp(total, state.cw, state.ch);
  return "STATS " + count + " " + total + " " + mean + " " + median + " " +
    biggest + " " + smallest + " " + cov;
}

function histogram(state, bucket) {
  const buckets = {};
  const tiles = state.allTiles();
  for (let i = 0; i < tiles.length; i += 1) {
    const key = Math.floor((tiles[i].w * tiles[i].h) / bucket);
    if (buckets[key] === undefined) {
      buckets[key] = 0;
    }
    buckets[key] += 1;
  }
  const keys = Object.keys(buckets).map(Number).sort((a, b) => a - b);
  const lines = ["HIST " + keys.length];
  for (let i = 0; i < keys.length; i += 1) {
    lines.push(keys[i] + " " + buckets[keys[i]]);
  }
  return lines;
}

function outerTotal(state) {
  let total = 0;
  const tiles = state.allTiles();
  for (let i = 0; i < tiles.length; i += 1) {
    total += tiles[i].outerArea();
  }
  return total;
}

module.exports = { areaList, medianLower, coverageBp, statsLine, histogram, outerTotal };
