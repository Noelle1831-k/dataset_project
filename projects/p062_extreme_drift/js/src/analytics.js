const query = require("./query");

function statsLine(session) {
  const runCount = session.runs.length;
  let total = 0;
  for (const run of session.runs) {
    total += run.score;
  }
  let average = 0;
  if (runCount > 0) {
    average = Math.floor(total / runCount);
  }
  const pair = query.leader(session);
  const leader = pair[0] === null ? "-" : pair[0];
  const best = pair[1];
  return "STATS cars=" + String(Object.keys(session.cars).length)
    + " runs=" + String(runCount)
    + " total=" + String(total)
    + " avg=" + String(average)
    + " best=" + String(best)
    + " leader=" + leader;
}

module.exports = { statsLine };
