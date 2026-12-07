const ranking = require("./ranking");

function collect(state) {
  const total = state.quests.length;
  let active = 0;
  let done = 0;
  let doneReward = 0;
  let pendingReward = 0;
  let totalPct = 0;
  for (const quest of state.quests) {
    const pct = quest.percent();
    totalPct += pct;
    if (quest.progress >= quest.target) {
      done += 1;
      doneReward += quest.reward;
    } else {
      active += 1;
      pendingReward += quest.reward;
    }
  }
  let average = 0;
  if (total > 0) {
    average = Math.floor(totalPct / total);
  }
  const best = ranking.bestQuest(state);
  const bestId = best === null ? 0 : best.qid;
  return { total, active, done, doneReward, pendingReward, average, bestId };
}

function formatStats(state) {
  const data = collect(state);
  return `S total=${data.total} active=${data.active} done=${data.done} `
    + `done_reward=${data.doneReward} pending_reward=${data.pendingReward} `
    + `avg_pct=${data.average} best=${data.bestId}`;
}

module.exports = { collect, formatStats };
