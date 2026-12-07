class Player {
  constructor(name, baseMs) {
    this.name = name;
    this.remaining = baseMs;
    this.used = 0;
    this.turns = 0;
  }
}

class GameState {
  constructor() {
    this.initialized = false;
    this.count = 0;
    this.baseMs = 0;
    this.incMs = 0;
    this.alertMs = 0;
    this.active = 0;
    this.paused = false;
    this.alerts = 0;
    this.players = [];
  }

  reset(count, baseMs, incMs, alertMs) {
    this.initialized = true;
    this.count = count;
    this.baseMs = baseMs;
    this.incMs = incMs;
    this.alertMs = alertMs;
    this.active = 0;
    this.paused = false;
    this.alerts = 0;
    this.players = [];
    for (let index = 0; index < count; index += 1) {
      this.players.push(new Player("Player" + String(index + 1), baseMs));
    }
  }

  activePlayer() {
    return this.players[this.active];
  }

  snapshot() {
    return {
      initialized: this.initialized,
      count: this.count,
      baseMs: this.baseMs,
      incMs: this.incMs,
      alertMs: this.alertMs,
      active: this.active,
      paused: this.paused,
      alerts: this.alerts,
      players: this.players.map((p) => [p.name, p.remaining, p.used, p.turns]),
    };
  }

  restore(data) {
    this.initialized = data.initialized;
    this.count = data.count;
    this.baseMs = data.baseMs;
    this.incMs = data.incMs;
    this.alertMs = data.alertMs;
    this.active = data.active;
    this.paused = data.paused;
    this.alerts = data.alerts;
    this.players = [];
    for (let index = 0; index < data.players.length; index += 1) {
      const row = data.players[index];
      const player = new Player(row[0], this.baseMs);
      player.name = row[0];
      player.remaining = row[1];
      player.used = row[2];
      player.turns = row[3];
      this.players.push(player);
    }
  }
}

module.exports = { Player, GameState };
