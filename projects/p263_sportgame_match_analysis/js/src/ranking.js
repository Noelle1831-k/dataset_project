"use strict";

function performanceScore(record) {
  const goals = record.goals;
  const assists = record.assists;
  const minutes = record.minutes;
  const rating = record.rating;
  const bonus = minutes >= 90 ? 50 : Math.floor(minutes / 2);
  return goals * 300 + assists * 180 + rating * 4 + bonus;
}

function rankMatches(matches, limit) {
  const decorated = [];
  for (const record of matches) {
    const score = performanceScore(record);
    decorated.push({ negative: -score, id: record.id, record, score });
  }
  decorated.sort((left, right) => {
    if (left.negative !== right.negative) {
      return left.negative - right.negative;
    }
    if (left.id < right.id) {
      return -1;
    }
    if (left.id > right.id) {
      return 1;
    }
    return 0;
  });
  let count = limit;
  if (count > decorated.length) {
    count = decorated.length;
  }
  const ranked = [];
  for (let index = 0; index < count; index += 1) {
    const item = decorated[index];
    ranked.push({ record: item.record, score: item.score });
  }
  return ranked;
}

function bestMatch(matches) {
  let best = null;
  let bestScore = 0;
  for (const record of matches) {
    const score = performanceScore(record);
    if (best === null || score > bestScore) {
      best = record;
      bestScore = score;
    } else if (score === bestScore && record.id < best.id) {
      best = record;
      bestScore = score;
    }
  }
  return { record: best, score: bestScore };
}

module.exports = { bestMatch, performanceScore, rankMatches };
