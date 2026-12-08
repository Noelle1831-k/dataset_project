"use strict";

// Integer statistical rollups and the protocol's canonical output formatters.

const { tagText, progressOf, scoreOf } = require("./domain");

function computeStats(quests) {
  const count = quests.length;
  let active = 0;
  let paused = 0;
  let complete = 0;
  let total = 0;
  let topScore = 0;
  const values = [];
  for (const quest of quests) {
    const progress = progressOf(quest);
    total += progress;
    values.push(progress);
    const score = scoreOf(quest);
    if (score > topScore) {
      topScore = score;
    }
    if (quest.status === "ACTIVE") {
      active += 1;
    } else if (quest.status === "PAUSED") {
      paused += 1;
    } else if (quest.status === "COMPLETE") {
      complete += 1;
    }
  }
  values.sort((a, b) => a - b);
  const mean = count ? Math.trunc(total / count) : 0;
  const median = count ? values[Math.trunc((count - 1) / 2)] : 0;
  const p90 = count ? values[Math.trunc(((count - 1) * 90) / 100)] : 0;
  return { count, active, paused, complete, mean, median, p90, topScore };
}

function renderStats(stats) {
  return "STATS count=" + stats.count + " active=" + stats.active +
    " paused=" + stats.paused + " complete=" + stats.complete +
    " mean_progress=" + stats.mean + " median_progress=" + stats.median +
    " p90_progress=" + stats.p90 + " top_score=" + stats.topScore;
}

function renderQuest(quest, history) {
  return "QUEST id=" + quest.id + " name=" + quest.name + " category=" + quest.category +
    " difficulty=" + quest.difficulty + " objectives=" + quest.objectives +
    " tags=" + tagText(quest.tags) + " done=" + quest.done + " status=" + quest.status +
    " progress=" + progressOf(quest) + " score=" + scoreOf(quest) + " history=" + history;
}

function renderRegister(quest, history) {
  return "OK REGISTER id=" + quest.id + " name=" + quest.name + " category=" + quest.category +
    " difficulty=" + quest.difficulty + " objectives=" + quest.objectives +
    " tags=" + tagText(quest.tags) + " done=" + quest.done + " status=" + quest.status +
    " progress=" + progressOf(quest) + " score=" + scoreOf(quest) + " history=" + history;
}

function renderUpdate(quest, history) {
  return "OK UPDATE id=" + quest.id + " done=" + quest.done + " status=" + quest.status +
    " progress=" + progressOf(quest) + " score=" + scoreOf(quest) + " history=" + history;
}

function renderRollback(quest, steps, history) {
  return "OK ROLLBACK id=" + quest.id + " steps=" + steps + " done=" + quest.done +
    " status=" + quest.status + " progress=" + progressOf(quest) +
    " score=" + scoreOf(quest) + " history=" + history;
}

function renderMatch(quest) {
  return "MATCH id=" + quest.id + " progress=" + progressOf(quest) + " status=" + quest.status +
    " category=" + quest.category + " score=" + scoreOf(quest);
}

function metricFor(quest, metric) {
  if (metric === "progress") {
    return progressOf(quest);
  }
  if (metric === "score") {
    return scoreOf(quest);
  }
  return quest.difficulty;
}

function renderRank(rank, quest, metric) {
  return "RANK rank=" + rank + " id=" + quest.id + " value=" + metricFor(quest, metric);
}

module.exports = {
  computeStats, renderStats, renderQuest, renderRegister,
  renderUpdate, renderRollback, renderMatch, renderRank,
};
