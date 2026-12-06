const ranking = require("./ranking");

function collectStats(state) {
  let totalTeams = 0;
  let totalPlayers = 0;
  let referees = 0;
  let played = 0;
  for (const event of state.events) {
    totalTeams += event.teamIds.length;
    totalPlayers += event.totalPlayers;
    if (event.referee !== "") {
      referees += 1;
    }
    if (event.played) {
      played += 1;
    }
  }
  let averagePlayers = 0;
  if (totalTeams > 0) {
    averagePlayers = Math.floor(totalPlayers / totalTeams);
  }
  return {
    events: state.events.length,
    teams: totalTeams,
    players: totalPlayers,
    referees,
    played,
    avgPlayers: averagePlayers,
    top: ranking.topPlayed(state),
  };
}

function printStats(state) {
  const stats = collectStats(state);
  const top = stats.top === 0 ? "NONE" : String(stats.top);
  console.log(
    "STATS",
    "events=" + String(stats.events),
    "teams=" + String(stats.teams),
    "players=" + String(stats.players),
    "referees=" + String(stats.referees),
    "played=" + String(stats.played),
    "avg_players=" + String(stats.avgPlayers),
    "top=" + top
  );
}

module.exports = { collectStats, printStats };
