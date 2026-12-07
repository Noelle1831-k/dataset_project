"use strict";

function lowerMedian(values) {
  if (values.length === 0) return 0;
  const ordered = values.slice().sort((a, b) => a - b);
  return ordered[Math.floor((ordered.length - 1) / 2)];
}

function percentile(values, percent) {
  if (values.length === 0) return 0;
  const ordered = values.slice().sort((a, b) => a - b);
  return ordered[Math.floor(((ordered.length - 1) * percent) / 100)];
}

function report(reg) {
  const monsters = reg.all();
  const hp = monsters.map((m) => m.hp);
  const rewards = monsters.map((m) => m.reward);
  const count = monsters.length;
  const totalReward = reg.rewardTotal();
  const defeated = reg.defeatedCount();
  const bosses = monsters.filter((m) => m.reward >= 50).length;
  const average = count === 0 ? 0 : Math.floor(totalReward / count);
  const avgHp = count === 0 ? 0 : Math.floor(hp.reduce((a, b) => a + b, 0) / count);
  const maximum = rewards.length === 0 ? 0 : Math.max(...rewards);
  return `REPORT monsters=${count} defeated=${defeated} reward_total=${totalReward} ` +
    `bosses=${bosses} avg_reward=${average} avg_hp=${avgHp} ` +
    `median_hp=${lowerMedian(hp)} p90_hp=${percentile(hp, 90)} max_reward=${maximum}`;
}

module.exports = { lowerMedian, percentile, report };
