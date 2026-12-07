const parser = require("./parser");

function filterJobs(store, args) {
  if (args.length === 0) {
    return { jobs: null, err: "ERR SYNTAX" };
  }
  const mode = args[0].toUpperCase();
  if (mode === "ALL") {
    if (args.length !== 1) return { jobs: null, err: "ERR SYNTAX" };
    return { jobs: store.ordered(), err: null };
  }
  if (!["DEST", "FREQ", "NAME", "ENABLED"].includes(mode)) {
    return { jobs: null, err: "ERR SYNTAX" };
  }
  if (args.length !== 2) return { jobs: null, err: "ERR SYNTAX" };
  const raw = args[1];
  let selected;
  if (mode === "DEST") {
    const wanted = parser.parseEnum(raw, parser.DESTINATIONS);
    if (wanted.err) return { jobs: null, err: wanted.err };
    selected = store.ordered().filter((job) => job.dest === wanted.value);
  } else if (mode === "FREQ") {
    const wanted = parser.parseEnum(raw, parser.FREQUENCIES);
    if (wanted.err) return { jobs: null, err: wanted.err };
    selected = store.ordered().filter((job) => job.freq === wanted.value);
  } else if (mode === "ENABLED") {
    const wanted = parser.parseIntToken(raw, 0, 1);
    if (wanted.err) return { jobs: null, err: wanted.err };
    selected = store.ordered().filter((job) => job.enabled === wanted.value);
  } else {
    selected = store.ordered().filter((job) => job.name.includes(raw));
  }
  return { jobs: selected, err: null };
}

function jobLine(job) {
  return "JOB " + job.id + " " + job.name + " " + job.dest + " " + job.freq +
    " " + job.priority + " " + job.size + " " + job.enabled + " " + job.lastDay;
}

function renderJobs(jobs) {
  const lines = ["JOBS " + jobs.length];
  for (const job of jobs) {
    lines.push(jobLine(job));
  }
  return lines;
}

module.exports = { filterJobs, jobLine, renderJobs };
