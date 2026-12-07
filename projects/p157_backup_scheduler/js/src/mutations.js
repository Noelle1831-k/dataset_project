const parser = require("./parser");
const { Job } = require("./store");
const ranking = require("./ranking");

function addJob(store, args) {
  if (args.length !== 6) {
    return "ERR SYNTAX";
  }
  const id = parser.parseIntToken(args[0], 1, 1000000);
  if (id.err) return id.err;
  const name = parser.parseName(args[1]);
  if (name.err) return name.err;
  const dest = parser.parseEnum(args[2], parser.DESTINATIONS);
  if (dest.err) return dest.err;
  const freq = parser.parseEnum(args[3], parser.FREQUENCIES);
  if (freq.err) return freq.err;
  const priority = parser.parseIntToken(args[4], 1, 5);
  if (priority.err) return priority.err;
  const size = parser.parseIntToken(args[5], 0, 1000000);
  if (size.err) return size.err;
  if (store.find(id.value) !== undefined) {
    return "ERR DUPLICATE";
  }
  store.jobs.set(id.value, new Job(id.value, name.value, dest.value,
    freq.value, priority.value, size.value));
  return null;
}

function updateJob(store, args) {
  if (args.length !== 3) {
    return "ERR SYNTAX";
  }
  const id = parser.parseIntToken(args[0], 1, 1000000);
  if (id.err) return id.err;
  const job = store.find(id.value);
  if (job === undefined) {
    return "ERR NOT_FOUND";
  }
  const field = args[1].toUpperCase();
  if (!parser.UPDATE_FIELDS.includes(field)) {
    return "ERR RANGE";
  }
  let parsed;
  if (field === "NAME") {
    parsed = parser.parseName(args[2]);
  } else if (field === "DEST") {
    parsed = parser.parseEnum(args[2], parser.DESTINATIONS);
  } else if (field === "FREQ") {
    parsed = parser.parseEnum(args[2], parser.FREQUENCIES);
  } else if (field === "PRIORITY") {
    parsed = parser.parseIntToken(args[2], 1, 5);
  } else {
    parsed = parser.parseIntToken(args[2], 0, 1000000);
  }
  if (parsed.err) return parsed.err;
  if (field === "NAME") job.name = parsed.value;
  else if (field === "DEST") job.dest = parsed.value;
  else if (field === "FREQ") job.freq = parsed.value;
  else if (field === "PRIORITY") job.priority = parsed.value;
  else job.size = parsed.value;
  return null;
}

function deleteJob(store, args) {
  if (args.length !== 1) return "ERR SYNTAX";
  const id = parser.parseIntToken(args[0], 1, 1000000);
  if (id.err) return id.err;
  if (!store.remove(id.value)) return "ERR NOT_FOUND";
  return null;
}

function toggleJob(store, args) {
  if (args.length !== 1) return "ERR SYNTAX";
  const id = parser.parseIntToken(args[0], 1, 1000000);
  if (id.err) return id.err;
  const job = store.find(id.value);
  if (job === undefined) return "ERR NOT_FOUND";
  job.enabled = job.enabled === 1 ? 0 : 1;
  return null;
}

function planJobs(store, day, capacity) {
  const selected = ranking.dueJobs(store, day);
  const runs = [];
  let used = 0;
  for (const job of selected) {
    if (job.size > capacity - used) continue;
    job.lastDay = day;
    used += job.size;
    runs.push(job);
  }
  return { runs: runs, used: used };
}

module.exports = { addJob, updateJob, deleteJob, toggleJob, planJobs };
