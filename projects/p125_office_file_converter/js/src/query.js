"use strict";

const parser = require("./parser");

function selectJobs(store, scope) {
  const picked = [];
  const ids = store.ids();
  for (let index = 0; index < ids.length; index += 1) {
    const job = store.get(ids[index]);
    if (scope === "ALL" || job.dst === scope) {
      picked.push(job);
    }
  }
  return picked;
}

function formatRow(job) {
  return "JOB " + job.id + " " + job.src + " " + job.dst + " " + job.status +
    " " + job.priority + " " + job.bytes;
}

function cmdList(store, args) {
  parser.expectArgs(args, 1);
  const scope = args[0].toUpperCase();
  if (scope !== "ALL" && parser.FORMATS.indexOf(scope) < 0) {
    throw new parser.Err("FORMAT");
  }
  const jobs = selectJobs(store, scope);
  const lines = ["LIST " + jobs.length];
  for (let index = 0; index < jobs.length; index += 1) {
    lines.push(formatRow(jobs[index]));
  }
  return lines;
}

function countWhere(store, field, value) {
  let total = 0;
  const ids = store.ids();
  for (let index = 0; index < ids.length; index += 1) {
    if (store.get(ids[index])[field] === value) {
      total += 1;
    }
  }
  return total;
}

module.exports = { selectJobs, formatRow, cmdList, countWhere };
