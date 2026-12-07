"use strict";

function summarize(heroes) {
  const scores = [];
  let total = 0;
  let best = 0;
  for (const hero of heroes) {
    total += hero.score;
    scores.push(hero.score);
    if (hero.score > best) {
      best = hero.score;
    }
  }
  if (scores.length === 0) {
    return { count: 0, avg: 0, median: 0, max: 0 };
  }
  scores.sort((left, right) => left - right);
  const median = scores[Math.floor((scores.length - 1) / 2)];
  return {
    count: scores.length,
    avg: Math.floor(total / scores.length),
    median,
    max: best,
  };
}

function renderSummary(stats) {
  return (
    `FILTER count=${stats.count} avg_score=${stats.avg} ` +
    `median_score=${stats.median} max_score=${stats.max}`
  );
}

function renderHero(hero) {
  return (
    `HERO id=${hero.id} cell=${hero.cell} hp=${hero.hp} power=${hero.power} ` +
    `armor=${hero.armor} kills=${hero.kills} score=${hero.score} status=${hero.status}`
  );
}

function renderRank(index, hero) {
  return `RANK n=${index} id=${hero.id} score=${hero.score} kills=${hero.kills}`;
}

module.exports = { summarize, renderSummary, renderHero, renderRank };
