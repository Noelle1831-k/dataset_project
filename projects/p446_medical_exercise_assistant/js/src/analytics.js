"use strict";

const query = require("./query");
const ranking = require("./ranking");
const data = require("./store");

function averageScore(store) {
  let total = 0;
  let count = 0;
  for (const bucket of store.prescriptions.values()) {
    for (const [exerciseId, record] of bucket.entries()) {
      const exercise = data.findExercise(store, exerciseId);
      if (exercise === null) {
        continue;
      }
      const values = ranking.metrics(record, exercise);
      total += values.score;
      count += 1;
    }
  }
  if (count === 0) {
    return 0;
  }
  return Math.floor(total / count);
}

function statsLine(store) {
  return `STATS ex=${store.exercises.size} patients=${data.patientCount(store)} ` +
    `prescriptions=${query.prescriptionCount(store)} ` +
    `sessions=${data.sessionCount(store)} avg=${averageScore(store)}`;
}

module.exports = { averageScore, statsLine };
