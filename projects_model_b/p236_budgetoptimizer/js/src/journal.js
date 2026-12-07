"use strict";

function createJournal() {
  const entries = [];

  return {
    size() {
      return entries.length;
    },
    record(kind, name, before, income, incomeEntries) {
      entries.push({ kind, name, before, income, incomeEntries });
    },
    rollback(steps, repo) {
      let income = 0;
      let incomeEntries = 0;
      for (let step = 0; step < steps; step += 1) {
        const entry = entries.pop();
        income = entry.income;
        incomeEntries = entry.incomeEntries;
        if (entry.before === null) {
          repo.drop(entry.name);
        } else {
          repo.restore(entry.before);
        }
      }
      return { income, incomeEntries };
    },
    kinds() {
      return entries.map((entry) => entry.kind);
    },
  };
}

module.exports = { createJournal };
