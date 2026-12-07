function matches(rec, mode) {
  if (mode === "ALL") {
    return true;
  }
  return rec.mode === mode;
}

function select(records, mode) {
  const out = [];
  for (let i = 0; i < records.length; i += 1) {
    if (matches(records[i], mode)) {
      out.push(records[i]);
    }
  }
  return out;
}

function selectIds(records, wanted) {
  const out = [];
  for (let i = 0; i < records.length; i += 1) {
    if (wanted.has(records[i].id)) {
      out.push(records[i]);
    }
  }
  return out;
}

function countMode(records, mode) {
  let total = 0;
  for (let i = 0; i < records.length; i += 1) {
    if (matches(records[i], mode)) {
      total += 1;
    }
  }
  return total;
}

module.exports = { matches, select, selectIds, countMode };
