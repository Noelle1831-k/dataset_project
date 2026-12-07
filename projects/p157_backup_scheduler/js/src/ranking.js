const parser = require("./parser");

function rankKey(job) {
  return [-job.priority, -job.size, job.id];
}

function compareRank(a, b) {
  const left = rankKey(a);
  const right = rankKey(b);
  for (let i = 0; i < left.length; i += 1) {
    if (left[i] !== right[i]) return left[i] - right[i];
  }
  return 0;
}

function planKey(job) {
  return [-job.priority, job.size, job.id];
}

function comparePlan(a, b) {
  const left = planKey(a);
  const right = planKey(b);
  for (let i = 0; i < left.length; i += 1) {
    if (left[i] !== right[i]) return left[i] - right[i];
  }
  return 0;
}

function rankJobs(store, rawK) {
  const k = parser.parseIntToken(rawK, 1, 1000000);
  if (k.err) return { jobs: null, err: k.err };
  const jobs = store.ordered().sort(compareRank);
  return { jobs: jobs.slice(0, k.value), err: null };
}

function isDue(job, day) {
  if (job.lastDay < 0) return true;
  if (day < job.lastDay) return false;
  const age = day - job.lastDay;
  if (job.freq === "DAILY") return age >= 1;
  if (job.freq === "WEEKLY") return age >= 7;
  return age >= 30;
}

function dueJobs(store, day) {
  const selected = [];
  for (const job of store.ordered()) {
    if (job.enabled === 1 && isDue(job, day)) {
      selected.push(job);
    }
  }
  return selected.sort(comparePlan);
}

function renderRanked(jobs) {
  const lines = ["RANK " + jobs.length];
  let position = 1;
  for (const job of jobs) {
    lines.push("RANKED " + position + " " + job.id + " " + job.name +
      " " + job.priority + " " + job.size);
    position += 1;
  }
  return lines;
}

module.exports = {
  rankKey, compareRank, planKey, comparePlan, rankJobs,
  isDue, dueJobs, renderRanked
};
