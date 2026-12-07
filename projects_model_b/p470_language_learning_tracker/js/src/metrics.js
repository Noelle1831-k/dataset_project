"use strict";

const { alertFor, masteryBps, progressBps } = require("./domain");

function percentile90(values) {
  if (values.length === 0) {
    return 0;
  }
  const ordered = values.slice().sort((a, b) => a - b);
  const index = Math.floor((90 * ordered.length + 99) / 100) - 1;
  return ordered[Math.max(0, Math.min(index, ordered.length - 1))];
}

function calculate(rows) {
  const minutes = rows.map((row) => row.minutes);
  const ordered = minutes.slice().sort((a, b) => a - b);
  const size = ordered.length;
  let median = 0;
  if (size % 2 === 1) {
    median = ordered[Math.floor(size / 2)];
  } else if (size > 0) {
    median = Math.floor((ordered[size / 2 - 1] + ordered[size / 2]) / 2);
  }
  let active = 0;
  let paused = 0;
  let totalMinutes = 0;
  let sessions = 0;
  let vocab = 0;
  let grammar = 0;
  for (const row of rows) {
    if (row.status === "active") {
      active += 1;
    } else {
      paused += 1;
    }
    totalMinutes += row.minutes;
    sessions += row.sessions;
    vocab += row.vocab;
    grammar += row.grammar;
  }
  const mean = size === 0 ? 0 : Math.floor(totalMinutes / size);
  return { learners: size, active, paused, minutes: totalMinutes, sessions,
    vocab, grammar, meanMinutes: mean, medianMinutes: median,
    p90Minutes: percentile90(minutes) };
}

function renderDetail(prefix, learner) {
  return prefix + " id=" + learner.learnerId + " name=" + learner.name
    + " status=" + learner.status + " sessions=" + learner.sessions
    + " minutes=" + learner.minutes + " vocab=" + learner.vocab
    + " grammar=" + learner.grammar + " target=" + learner.target
    + " progress_bps=" + progressBps(learner) + " mastery_bps="
    + masteryBps(learner) + " alert=" + alertFor(learner);
}

function renderSummary(stats) {
  return "SUMMARY learners=" + stats.learners + " active=" + stats.active
    + " paused=" + stats.paused + " minutes=" + stats.minutes
    + " sessions=" + stats.sessions + " vocab=" + stats.vocab
    + " grammar=" + stats.grammar + " mean_minutes=" + stats.meanMinutes
    + " median_minutes=" + stats.medianMinutes + " p90_minutes=" + stats.p90Minutes;
}

function renderRank(position, learner, metric, value) {
  return "RANK rank=" + position + " id=" + learner.learnerId
    + " metric=" + metric + " value=" + value;
}

module.exports = { percentile90, calculate, renderDetail, renderSummary, renderRank };
