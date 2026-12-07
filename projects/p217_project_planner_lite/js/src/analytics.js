"use strict";

const { DONE, OPEN, OVERDUE } = require("./store");

function medianEffort(efforts) {
  if (efforts.length === 0) {
    return 0;
  }
  const values = efforts.slice().sort((a, b) => a - b);
  const middle = Math.floor(values.length / 2);
  if (values.length % 2 === 1) {
    return values[middle];
  }
  return Math.floor((values[middle - 1] + values[middle]) / 2);
}

function reportStats(store) {
  let done = 0;
  let openCount = 0;
  let overdue = 0;
  let effortSum = 0;
  let progressSum = 0;
  let prioritySum = 0;
  let onTime = 0;
  const efforts = [];
  for (const task of store.tasks.values()) {
    const status = task.status(store.today);
    if (status === DONE) {
      done += 1;
      if (task.doneDay <= task.deadline) {
        onTime += 1;
      }
    } else if (status === OPEN) {
      openCount += 1;
    } else {
      overdue += 1;
    }
    effortSum += task.effort;
    progressSum += task.progress;
    prioritySum += task.priority;
    efforts.push(task.effort);
  }
  const completion = (store.count() === 0 || effortSum === 0) ? 0 :
    Math.floor((progressSum * 10000) / effortSum);
  const med = medianEffort(efforts);
  const score = done * 500 + onTime * 300 + prioritySum * 10 - overdue * 200;
  return ["STATS " + store.count() + " " + openCount + " " + done + " " +
    overdue + " " + effortSum + " " + progressSum + " " + completion + " " +
    med + " " + score];
}

module.exports = { medianEffort, reportStats };
