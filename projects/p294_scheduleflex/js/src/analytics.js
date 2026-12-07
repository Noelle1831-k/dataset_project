"use strict";

const store = require("./store");

function medianDuration(st) {
  const durations = [];
  for (const task of st.tasks.values()) {
    durations.push(task.duration);
  }
  if (durations.length === 0) {
    return 0;
  }
  durations.sort(function (a, b) {
    return a - b;
  });
  const index = Math.floor((durations.length - 1) / 2);
  return durations[index];
}

function meanPriority(st) {
  let total = 0;
  let count = 0;
  for (const task of st.tasks.values()) {
    total += task.priority;
    count += 1;
  }
  if (count === 0) {
    return 0;
  }
  return Math.floor(total / count);
}

function utilisationBp(booked, capacity) {
  if (capacity <= 0) {
    return 0;
  }
  return Math.floor((booked * 10000) / capacity);
}

function statsLine(st) {
  let scheduled = 0;
  let pending = 0;
  let booked = 0;
  let late = 0;
  for (const task of st.tasks.values()) {
    if (task.start < 0) {
      pending += 1;
      continue;
    }
    scheduled += 1;
    booked += task.duration;
    if (task.start + task.duration > task.deadline) {
      late += 1;
    }
  }
  const capacity = store.usableCapacity(st);
  const util = utilisationBp(booked, capacity);
  const meanPri = meanPriority(st);
  const medDur = medianDuration(st);
  return (
    "STATS scheduled=" + scheduled + " pending=" + pending + " booked=" + booked +
    " capacity=" + capacity + " util=" + util + " mean_pri=" + meanPri +
    " med_dur=" + medDur + " late=" + late
  );
}

module.exports = { medianDuration, meanPriority, utilisationBp, statsLine };
