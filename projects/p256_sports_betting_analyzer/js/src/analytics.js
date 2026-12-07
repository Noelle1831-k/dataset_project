const query = require("./query");

function truncDiv(numerator, denominator) {
  if (denominator === 0) {
    return 0;
  }
  if (numerator >= 0) {
    return Math.floor(numerator / denominator);
  }
  return -Math.floor(-numerator / denominator);
}

function summarize(state) {
  const counts = query.statusCounts(state);
  const settled = counts.won + counts.lost;
  let turnover = 0;
  let profit = 0;
  let maxWin = 0;
  for (const bet of query.settledBets(state)) {
    turnover += bet.stake;
    profit += bet.payout - bet.stake;
    if (bet.payout > maxWin) {
      maxWin = bet.payout;
    }
  }
  const open = query.openStake(state);
  const avgStake = settled > 0 ? Math.floor(turnover / settled) : 0;
  const roi = turnover > 0 ? truncDiv(profit * 10000, turnover) : 0;
  const winRate = settled > 0 ? Math.floor((counts.won * 10000) / settled) : 0;
  return [
    "STATS",
    state.bankroll,
    state.bets.length,
    counts.pending,
    settled,
    counts.won,
    counts.lost,
    turnover,
    profit,
    roi,
    winRate,
    avgStake,
    open,
    maxWin,
  ].join(" ");
}

module.exports = { truncDiv, summarize };
