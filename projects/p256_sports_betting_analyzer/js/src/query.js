function findMatch(state, mid) {
  for (const match of state.matches) {
    if (match.mid === mid) {
      return match;
    }
  }
  return null;
}

function findBet(state, bid) {
  for (const bet of state.bets) {
    if (bet.bid === bid) {
      return bet;
    }
  }
  return null;
}

function pendingForMatch(state, mid) {
  return state.bets.filter((bet) => bet.mid === mid && bet.status === "PENDING");
}

function statusCounts(state) {
  let pending = 0;
  let won = 0;
  let lost = 0;
  for (const bet of state.bets) {
    if (bet.status === "PENDING") {
      pending += 1;
    } else if (bet.status === "WON") {
      won += 1;
    } else {
      lost += 1;
    }
  }
  return { pending, won, lost };
}

function openStake(state) {
  let total = 0;
  for (const bet of state.bets) {
    if (bet.status === "PENDING") {
      total += bet.stake;
    }
  }
  return total;
}

function settledBets(state) {
  return state.bets.filter((bet) => bet.status !== "PENDING");
}

module.exports = {
  findMatch,
  findBet,
  pendingForMatch,
  statusCounts,
  openStake,
  settledBets,
};
