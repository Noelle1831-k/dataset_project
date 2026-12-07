"use strict";

function statsCommand(store, parts) {
  if (parts.length !== 1) {
    return "ERR ARGS";
  }
  const total = store.count();
  let pending = 0;
  let active = 0;
  let done = 0;
  let totalDuration = 0;
  let doneDuration = 0;
  let prioritySum = 0;
  let priorityMax = 0;
  let earliest = 0;
  let hasEarliest = false;
  const durations = [];
  for (const task of store.ordered()) {
    const status = task.status();
    if (status === "PENDING") {
      pending += 1;
    } else if (status === "ACTIVE") {
      active += 1;
    } else {
      done += 1;
    }
    totalDuration += task.duration;
    if (status === "DONE") {
      doneDuration += task.duration;
    }
    prioritySum += task.priority;
    if (task.priority > priorityMax) {
      priorityMax = task.priority;
    }
    durations.push(task.duration);
    if (status !== "DONE" && (!hasEarliest || task.deadline < earliest)) {
      earliest = task.deadline;
      hasEarliest = true;
    }
  }
  const average = total === 0 ? 0 : Math.floor(prioritySum / total);
  const completion = total === 0 ? 0 : Math.floor(done * 10000 / total);
  durations.sort((left, right) => left - right);
  const median = total === 0 ? 0 : durations[Math.floor((total - 1) / 2)];
  const remaining = totalDuration - doneDuration;
  return [
    "STATS " + total + " " + pending + " " + active + " " + done,
    "PRIORITY " + prioritySum + " " + average + " " + priorityMax,
    "DURATION " + totalDuration + " " + doneDuration + " " + remaining,
    "COMPLETION " + completion,
    "MEDIAN " + median,
    "EARLIEST " + earliest,
  ].join("\n");
}

module.exports = { statsCommand };
