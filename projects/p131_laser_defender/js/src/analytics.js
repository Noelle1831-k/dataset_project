const ranking = require("./ranking");
const store = require("./store");

function stateLine(state) {
  const ship = state.ship;
  const status = store.shipDown(state) ? "DESTROYED" : "ACTIVE";
  return "STATE " + status +
    " hull=" + ship.hull + " maxhull=" + ship.max_hull +
    " energy=" + ship.energy + " maxenergy=" + ship.max_energy +
    " shield=" + ship.shield + " laser=" + ship.laser +
    " x=" + ship.x + " y=" + ship.y +
    " tick=" + state.tick + " score=" + state.score +
    " kills=" + state.kills + " damage=" + state.damage;
}

function statsLine(state) {
  const enemies = store.countKind(state, "E");
  const obstacles = store.countKind(state, "O");
  const powerups = store.countKind(state, "P");
  let totalHp = 0;
  for (const entity of state.entities) {
    if (entity.kind === "E") {
      totalHp += entity.hp;
    }
  }
  const summary = ranking.threatSummary(state);
  const totalThreat = summary[0];
  const average = summary[1];
  const median = summary[2];
  const high = summary[3];
  const maximum = summary[4];
  const nearest = ranking.nearestEnemy(state);
  return "STATS enemies=" + enemies +
    " obstacles=" + obstacles + " powerups=" + powerups +
    " total_hp=" + totalHp + " total_threat=" + totalThreat +
    " avg_threat=" + average + " median_threat=" + median +
    " max_threat=" + maximum + " high_threat=" + high +
    " nearest=" + nearest + " score=" + state.score +
    " kills=" + state.kills + " damage=" + state.damage +
    " tick=" + state.tick;
}

module.exports = { stateLine, statsLine };
