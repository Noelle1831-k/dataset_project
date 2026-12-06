const { CATEGORY_WEIGHTS } = require("./parser");

function riskScore(record, occurrences) {
  const base = record.severity * CATEGORY_WEIGHTS[record.category];
  const repeat = (occurrences[record.source] || 0) * 7;
  return base + repeat + (record.id % 5);
}

function rankedRecords(records, occurrences, limit) {
  const decorated = [];
  for (const record of records) {
    decorated.push({ record, score: riskScore(record, occurrences) });
  }
  decorated.sort((left, right) => {
    if (left.score !== right.score) {
      return right.score - left.score;
    }
    if (left.record.severity !== right.record.severity) {
      return right.record.severity - left.record.severity;
    }
    return left.record.id - right.record.id;
  });
  if (limit === null) {
    return decorated;
  }
  return decorated.slice(0, limit);
}

function planResponse(records, occurrences, capacity) {
  const items = records.slice().sort((left, right) => left.id - right.id);
  const count = items.length;
  const dp = new Array(capacity + 1).fill(0);
  const take = [];
  for (let index = 0; index < count; index += 1) {
    take.push(new Array(capacity + 1).fill(false));
  }
  for (let index = 0; index < count; index += 1) {
    const record = items[index];
    const cost = Math.floor((record.severity + 9) / 10);
    const value = riskScore(record, occurrences);
    let current = capacity;
    while (current >= cost) {
      const candidate = dp[current - cost] + value;
      if (candidate > dp[current]) {
        dp[current] = candidate;
        take[index][current] = true;
      }
      current -= 1;
    }
  }
  const chosen = [];
  let cursor = capacity;
  let index = count - 1;
  while (index >= 0) {
    if (take[index][cursor]) {
      chosen.push(items[index].id);
      cursor -= Math.floor((items[index].severity + 9) / 10);
    }
    index -= 1;
  }
  chosen.sort((left, right) => left - right);
  let costUsed = 0;
  for (const recordId of chosen) {
    for (const record of items) {
      if (record.id === recordId) {
        costUsed += Math.floor((record.severity + 9) / 10);
        break;
      }
    }
  }
  return { value: dp[capacity], cost: costUsed, chosen };
}

module.exports = { riskScore, rankedRecords, planResponse };
