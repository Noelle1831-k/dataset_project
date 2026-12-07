"use strict";

const { STATUS_ACTIVE, STATUS_READY, STATUS_COMPLETED, percentBps } = require("./domain");

function medianReward(quests) {
  const rewards = quests.map((quest) => quest.reward).sort((left, right) => left - right);
  const count = rewards.length;
  if (count === 0) return 0;
  if (count % 2 === 1) return rewards[Math.floor(count / 2)];
  return Math.floor((rewards[count / 2 - 1] + rewards[count / 2]) / 2);
}

function evaluateMetrics(quests, xp) {
  let totalReward = 0;
  let progressTotal = 0;
  let completed = 0;
  let active = 0;
  let ready = 0;
  for (const quest of quests) {
    totalReward += quest.reward;
    progressTotal += percentBps(quest);
    if (quest.status === STATUS_ACTIVE) active += 1;
    if (quest.status === STATUS_READY) ready += 1;
    if (quest.status === STATUS_COMPLETED) completed += 1;
  }
  const count = quests.length;
  const meanReward = count > 0 ? Math.floor(totalReward / count) : 0;
  let outliers = 0;
  for (const quest of quests) {
    if (quest.reward > meanReward + 1000) outliers += 1;
  }
  return {
    count, active, ready, completed, xp, totalReward, meanReward,
    medianReward: medianReward(quests),
    completionBps: count > 0 ? Math.floor((completed * 10000) / count) : 0,
    avgProgressBps: count > 0 ? Math.floor(progressTotal / count) : 0,
    outliers
  };
}

function topQuest(quests) {
  if (quests.length === 0) return undefined;
  const ranked = quests.slice().sort((left, right) => {
    if (left.reward !== right.reward) return right.reward - left.reward;
    if (left.id < right.id) return -1;
    if (left.id > right.id) return 1;
    return 0;
  });
  return ranked[0];
}

function renderReport(quests, xp) {
  const metrics = evaluateMetrics(quests, xp);
  const top = topQuest(quests);
  const lines = [`REPORT quests=${metrics.count} active=${metrics.active} ready=${metrics.ready} completed=${metrics.completed} xp=${xp}`];
  lines.push(`METRICS mean_reward=${metrics.meanReward} median_reward=${metrics.medianReward} completion_bps=${metrics.completionBps} avg_progress_bps=${metrics.avgProgressBps} outliers=${metrics.outliers} total_reward=${metrics.totalReward}`);
  if (top === undefined) lines.push("TOP id=- reward=0 percent=0");
  else lines.push(`TOP id=${top.id} reward=${top.reward} percent=${percentBps(top)}`);
  return lines;
}

module.exports = { medianReward, evaluateMetrics, topQuest, renderReport };
