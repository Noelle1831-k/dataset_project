"use strict";

const { WEAPONS, ABILITIES, DIRS, createState, spawnEnemies, clamp, upgradeLevel, upgradeCost, applyUpgrade } = require("./domain");
const { decodeInt, validateKeys } = require("./lexer");
const { createJournal } = require("./journal");
const { createRegistry } = require("./registry");

function createEngine() {
  // Stateful command engine; every mutator returns { ok, code, lines }.
  const engine = {
    state: createState(),
    registry: createRegistry(),
    journal: createJournal(),

    bad(code) {
      return { ok: false, code, lines: [] };
    },

    snap() {
      this.journal.record(this.state, this.registry.roster());
    },

    init(pairs) {
      if (!validateKeys(pairs, ["level", "hp", "ammo", "score"])) return this.bad("SYNTAX");
      const values = [
        decodeInt(pairs.level, 1, 20), decodeInt(pairs.hp, 10, 500),
        decodeInt(pairs.ammo, 1, 999), decodeInt(pairs.score, 0, 999999),
      ];
      if (values.some((value) => value === null)) return this.bad("RANGE");
      if (this.state.initialized) return this.bad("ALREADY_INIT");
      const [level, hp, ammo, score] = values;
      this.state = createState({ initialized: true, level, hp, maxHp: hp, ammo, score });
      this.registry.replace(spawnEnemies(level));
      this.journal.clear();
      const line = `OK INIT level=${level} enemies=${this.registry.count()} hp=${hp} ammo=${ammo} score=${score} pos=0,0 turn=0`;
      return { ok: true, code: "", lines: [line] };
    },

    move(pairs) {
      if (!validateKeys(pairs, ["dir"], ["steps"])) return this.bad("SYNTAX");
      if (!this.state.initialized) return this.bad("NOT_INIT");
      const direction = pairs.dir.toLowerCase();
      if (!Object.prototype.hasOwnProperty.call(DIRS, direction)) return this.bad("RANGE");
      const steps = decodeInt(pairs.steps === undefined ? "1" : pairs.steps, 1, 3);
      if (steps === null) return this.bad("RANGE");
      this.snap();
      const [dx, dy] = DIRS[direction];
      this.state.x = clamp(this.state.x + dx * steps, 0, 7);
      this.state.y = clamp(this.state.y + dy * steps, 0, 7);
      this.state.turn += 1;
      this.state.moves += 1;
      return { ok: true, code: "", lines: [`OK MOVE dir=${direction} steps=${steps} pos=${this.state.x},${this.state.y} turn=${this.state.turn}`] };
    },

    engage(pairs) {
      if (!validateKeys(pairs, ["weapon", "target"])) return this.bad("SYNTAX");
      if (!this.state.initialized) return this.bad("NOT_INIT");
      const targetId = decodeInt(pairs.target, 1, 99);
      const weapon = pairs.weapon.toLowerCase();
      if (targetId === null || !Object.prototype.hasOwnProperty.call(WEAPONS, weapon)) return this.bad("RANGE");
      const enemy = this.registry.get(targetId);
      if (enemy === undefined) return this.bad("NOT_FOUND");
      if (enemy.status !== "alive") return this.bad("DEAD");
      const [base, cost] = WEAPONS[weapon];
      if (this.state.ammo < cost) return this.bad("AMMO");
      this.snap();
      const damage = base + this.state.damageLevel * 5;
      const actual = Math.min(damage, enemy.hp);
      enemy.hp -= actual;
      this.state.damageDealt += actual;
      this.state.ammo -= cost;
      this.state.turn += 1;
      if (enemy.hp === 0) {
        enemy.status = "dead";
        this.state.kills += 1;
        this.state.score += enemy.bounty;
      }
      const line = `OK ENGAGE target=${targetId} weapon=${weapon} damage=${actual} hp_left=${enemy.hp} status=${enemy.status} score=${this.state.score} ammo=${this.state.ammo} turn=${this.state.turn}`;
      return { ok: true, code: "", lines: [line] };
    },

    upgrade(pairs) {
      if (!validateKeys(pairs, ["ability"])) return this.bad("SYNTAX");
      if (!this.state.initialized) return this.bad("NOT_INIT");
      const ability = pairs.ability.toLowerCase();
      if (!ABILITIES.includes(ability)) return this.bad("RANGE");
      const level = upgradeLevel(this.state, ability);
      if (level >= 5) return this.bad("RANGE");
      const cost = upgradeCost(ability, level);
      if (this.state.score < cost) return this.bad("SCORE");
      this.snap();
      this.state.score -= cost;
      applyUpgrade(this.state, ability);
      this.state.upgrades += 1;
      this.state.turn += 1;
      const line = `OK UPGRADE ability=${ability} level=${level + 1} cost=${cost} score=${this.state.score} ammo=${this.state.ammo} turn=${this.state.turn}`;
      return { ok: true, code: "", lines: [line] };
    },

    rollback(pairs) {
      if (pairs === null || Object.keys(pairs).length > 0) return this.bad("SYNTAX");
      if (!this.state.initialized) return this.bad("NOT_INIT");
      const snapshot = this.journal.undo();
      if (snapshot === null) return this.bad("EMPTY");
      this.state = snapshot.state;
      this.registry.replace(snapshot.enemies);
      const line = `OK ROLLBACK turn=${this.state.turn} score=${this.state.score} depth=${this.journal.depth()}`;
      return { ok: true, code: "", lines: [line] };
    },
  };
  return engine;
}

module.exports = { createEngine };
