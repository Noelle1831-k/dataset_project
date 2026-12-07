"use strict";

const SLOTS = 28;
const DAYS_PER_CYCLE = 7;
const WEEKDAY_NAMES = ["MON", "TUE", "WED", "THU", "FRI", "SAT", "SUN"];
const METRIC_NAMES = ["score", "minutes", "adherence", "streak"];
const STATUS = Object.freeze({
  NO_DATA: "NO_DATA", ON_TRACK: "ON_TRACK",
  AT_RISK: "AT_RISK", OFF_TRACK: "OFF_TRACK",
});

function weekdayMask(index) {
  return 1 << index;
}

function createRoutine(id, name, target, priority, daysMask) {
  if (target < 1 || target > 1440) throw new Error("target");
  if (priority < 1 || priority > 5) throw new Error("priority");
  if (daysMask <= 0 || daysMask >= 128) throw new Error("days");
  return { id, name, target, priority, daysMask, logs: new Array(SLOTS).fill(-1) };
}

function cloneRoutine(routine) {
  return { id: routine.id, name: routine.name, target: routine.target,
    priority: routine.priority, daysMask: routine.daysMask,
    logs: routine.logs.slice() };
}

function isScheduled(daysMask, slot) {
  return (daysMask & weekdayMask(slot % DAYS_PER_CYCLE)) !== 0;
}

function daysLabel(daysMask) {
  return WEEKDAY_NAMES.filter((name, index) => (daysMask & weekdayMask(index)) !== 0)
    .join(",");
}

function scheduledCount(daysMask) {
  let count = 0;
  let bits = daysMask;
  while (bits > 0) {
    count += bits & 1;
    bits >>= 1;
  }
  return count * 4;
}

function statusFor(logged, adherenceBp) {
  if (logged === 0) return STATUS.NO_DATA;
  if (adherenceBp >= 7000) return STATUS.ON_TRACK;
  if (adherenceBp >= 4000) return STATUS.AT_RISK;
  return STATUS.OFF_TRACK;
}

module.exports = { SLOTS, METRIC_NAMES, STATUS, createRoutine, cloneRoutine,
  isScheduled, daysLabel, scheduledCount, statusFor };
