function rankedPlayers(state) {
  const rows = [];
  for (let index = 0; index < state.count; index += 1) {
    const player = state.players[index];
    rows.push({
      index,
      remaining: player.remaining,
      used: player.used,
      turns: player.turns,
    });
  }
  rows.sort((left, right) => {
    if (left.remaining !== right.remaining) {
      return right.remaining - left.remaining;
    }
    if (left.used !== right.used) {
      return left.used - right.used;
    }
    return left.index - right.index;
  });
  return rows;
}

function formatRank(state) {
  const rows = rankedPlayers(state);
  const parts = ["RANK", String(rows.length)];
  for (let index = 0; index < rows.length; index += 1) {
    const row = rows[index];
    parts.push(String(row.index + 1));
    parts.push(String(row.remaining));
    parts.push(String(row.used));
  }
  return parts.join(" ");
}

function bestPlayer(state) {
  const rows = rankedPlayers(state);
  if (rows.length === 0) {
    return 0;
  }
  return rows[0].index + 1;
}

module.exports = { rankedPlayers, formatRank, bestPlayer };
