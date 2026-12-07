const query = require("./query");

function rankedEntries(ds) {
  const result = query.freqTable(ds, null, null);
  const entries = result.table.slice();
  const n = entries.length;
  let i = 0;
  while (i < n - 1) {
    let best = i;
    let j = i + 1;
    while (j < n) {
      if (entries[j][1] > entries[best][1]) {
        best = j;
      } else if (entries[j][1] === entries[best][1] && entries[j][0] < entries[best][0]) {
        best = j;
      }
      j += 1;
    }
    if (best !== i) {
      const swap = entries[i];
      entries[i] = entries[best];
      entries[best] = swap;
    }
    i += 1;
  }
  return { entries, matched: result.matched };
}

function printTop(ds, name, count) {
  const ranked = rankedEntries(ds);
  const entries = ranked.entries;
  let returned = count;
  if (returned > entries.length) {
    returned = entries.length;
  }
  console.log("TOP " + name + " " + returned);
  let rank = 1;
  while (rank <= returned) {
    const entry = entries[rank - 1];
    console.log("r " + rank + " v " + entry[0] + " c " + entry[1]);
    rank += 1;
  }
}

module.exports = { rankedEntries, printTop };
