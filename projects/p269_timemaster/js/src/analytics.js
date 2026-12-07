"use strict";

const store = require("./store");

function topTag(state) {
  const counts = {};
  for (let i = 0; i < state.tasks.length; i += 1) {
    const tag = state.tasks[i].tag;
    counts[tag] = (counts[tag] || 0) + 1;
  }
  const names = Object.keys(counts).sort();
  let best = "-";
  let bestCount = 0;
  for (let i = 0; i < names.length; i += 1) {
    if (counts[names[i]] > bestCount) {
      bestCount = counts[names[i]];
      best = names[i];
    }
  }
  return best;
}

function statsReport(state) {
  const total = state.tasks.length;
  const active = store.countState(state, store.ACTIVE);
  const done = store.countState(state, store.DONE);
  const missed = store.countState(state, store.MISSED);
  let sumRem = 0;
  let sumSpent = 0;
  let sumPrio = 0;
  for (let i = 0; i < state.tasks.length; i += 1) {
    const task = state.tasks[i];
    sumRem += task.rem;
    sumSpent += task.spent;
    sumPrio += task.prio;
  }
  const avg = total === 0 ? 0 : Math.floor((sumPrio * 100) / total);
  return "OK STATS " + total + " " + active + " " + done + " " + missed + " " +
    sumRem + " " + sumSpent + " " + avg + " " + topTag(state);
}

function tagRows(state) {
  const groups = {};
  for (let i = 0; i < state.tasks.length; i += 1) {
    const task = state.tasks[i];
    if (!groups[task.tag]) {
      groups[task.tag] = { count: 0, minutes: 0, spent: 0 };
    }
    const row = groups[task.tag];
    row.count += 1;
    row.minutes += task.minutes;
    row.spent += task.spent;
  }
  const tags = Object.keys(groups).sort(function (a, b) {
    if (groups[a].count !== groups[b].count) {
      return groups[b].count - groups[a].count;
    }
    return a < b ? -1 : 1;
  });
  return { tags: tags, groups: groups };
}

function tagsReport(state) {
  const bundle = tagRows(state);
  const lines = ["OK TAGS " + bundle.tags.length];
  for (let i = 0; i < bundle.tags.length; i += 1) {
    const tag = bundle.tags[i];
    const row = bundle.groups[tag];
    lines.push("TAG " + tag + " " + row.count + " " + row.minutes + " " + row.spent);
  }
  return lines;
}

module.exports = { topTag, statsReport, tagRows, tagsReport };
