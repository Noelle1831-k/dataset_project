const { parseIntStrict, arity } = require("./parser");
const analytics = require("./analytics");

function cmdRank(state, tokens) {
  if (!arity(tokens, 2)) {
    console.log("ERR SYNTAX");
    return;
  }
  const k = parseIntStrict(tokens[1], 1, 64);
  if (k === null) {
    console.log("ERR ARG");
    return;
  }
  const rows = state.facilities.map((facility) => ({
    facility,
    score: analytics.score(facility),
  }));
  rows.sort((a, b) => {
    if (a.score !== b.score) {
      return b.score - a.score;
    }
    if (a.facility.income !== b.facility.income) {
      return b.facility.income - a.facility.income;
    }
    return a.facility.fid - b.facility.fid;
  });
  const count = Math.min(k, rows.length);
  console.log(`RANK ${count}`);
  for (let i = 0; i < count; i += 1) {
    const f = rows[i].facility;
    console.log(`R ${i + 1} ${f.fid} ${f.kind} ${rows[i].score} ${f.income}`);
  }
}

module.exports = { cmdRank };
