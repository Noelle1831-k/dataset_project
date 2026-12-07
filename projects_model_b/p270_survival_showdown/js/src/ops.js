"use strict";
const domain = require("./domain");
const { checkKeys, decodeChoice, decodeIdent, decodeInteger } = require("./lexer");
const { createRegistry } = require("./registry");
const { createJournal } = require("./journal");
const metrics = require("./metrics");
const { buildFilter } = require("./search");

function createEngine() {
  const engine = {
    initialized: false, player: null, registry: createRegistry(),
    journal: createJournal(), score: 0, kills: 0, tick: 0, handle: null,
  };

  function capture() {
    return { player: engine.player, enemies: engine.registry.snapshot(),
      score: engine.score, kills: engine.kills, tick: engine.tick };
  }

  function restore(state) {
    engine.player = state.player;
    engine.registry.restore(state.enemies);
    engine.score = state.score;
    engine.kills = state.kills;
    engine.tick = state.tick;
  }

  function record() {
    return engine.journal.record(capture());
  }

  function initialize(tokens) {
    if (engine.initialized) {
      return { ok: false, lines: ["ERR STATE"] };
    }
    const missing = checkKeys(tokens, ["hp", "ammo", "armor", "sector", "wave"]);
    if (missing) {
      return { ok: false, lines: ["ERR " + missing] };
    }
    const bounds = { hp: [1, domain.HP_CAP], ammo: [0, domain.AMMO_CAP],
      armor: [0, domain.ARMOR_CAP], sector: [0, 9], wave: [1, 9] };
    const values = {};
    for (const key of Object.keys(bounds)) {
      const decoded = decodeInteger(tokens[key], bounds[key][0], bounds[key][1]);
      if (decoded.error) {
        return { ok: false, lines: ["ERR " + decoded.error] };
      }
      values[key] = decoded.value;
    }
    engine.player = domain.buildPlayer(values.hp, values.ammo, values.armor,
      values.sector, values.wave);
    engine.registry = createRegistry();
    engine.journal = createJournal();
    engine.score = 0;
    engine.kills = 0;
    engine.tick = 0;
    engine.initialized = true;
    record();
    return { ok: true, lines: [`OK INIT hp=${engine.player.hp} ammo=${engine.player.ammo} armor=${engine.player.armor} sector=${engine.player.sector} wave=${engine.player.baseWave}`] };
  }

  function spawn(tokens) {
    const err = checkKeys(tokens, ["id", "kind", "hp", "threat", "sector"]);
    if (err) {
      return { ok: false, lines: ["ERR " + err] };
    }
    const ident = decodeIdent(tokens.id);
    const kind = decodeChoice(tokens.kind, domain.KINDS);
    const hp = decodeInteger(tokens.hp, 1, domain.HP_CAP);
    const threat = decodeInteger(tokens.threat, 1, 20);
    const sector = decodeInteger(tokens.sector, 0, domain.MAX_SECTOR);
    if (ident.error || kind.error || hp.error || threat.error || sector.error) {
      return { ok: false, lines: ["ERR BAD_ARG"] };
    }
    engine.tick += 1;
    const enemy = domain.buildEnemy(ident.value, kind.value, hp.value,
      threat.value, sector.value, engine.tick);
    const code = engine.registry.add(enemy);
    if (code) {
      engine.tick -= 1;
      return { ok: false, lines: ["ERR " + code] };
    }
    record();
    return { ok: true, lines: [`OK SPAWN id=${enemy.ident} kind=${enemy.kind} hp=${enemy.hp} threat=${enemy.threat} sector=${enemy.sector} active=${engine.registry.activeCount()}`] };
  }

  function engage(tokens) {
    const err = checkKeys(tokens, ["id", "weapon", "power"]);
    if (err) {
      return { ok: false, lines: ["ERR " + err] };
    }
    const ident = decodeIdent(tokens.id);
    const weapon = decodeChoice(tokens.weapon, domain.WEAPON_KEYS);
    const power = decodeInteger(tokens.power, 1, 9);
    if (ident.error || weapon.error || power.error) {
      return { ok: false, lines: ["ERR BAD_ARG"] };
    }
    const enemy = engine.registry.get(ident.value);
    if (enemy === undefined) {
      return { ok: false, lines: ["ERR NOT_FOUND"] };
    }
    if (!domain.isAlive(engine.player)) {
      return { ok: false, lines: ["ERR STATE"] };
    }
    if (!enemy.active) {
      return { ok: false, lines: ["ERR INACTIVE"] };
    }
    const spec = domain.WEAPONS[weapon.value];
    if (Math.abs(engine.player.sector - enemy.sector) > spec.reach) {
      return { ok: false, lines: ["ERR RANGE"] };
    }
    if (engine.player.ammo < spec.cost) {
      return { ok: false, lines: ["ERR AMMO"] };
    }
    engine.player.ammo -= spec.cost;
    const damage = power.value * spec.multiplier;
    enemy.hp = Math.max(0, enemy.hp - damage);
    const killed = enemy.hp <= 0;
    let retaliation = 0;
    if (killed) {
      enemy.active = false;
      engine.kills += 1;
      const wave = domain.currentWave(engine.player, engine.kills);
      const gain = (20 + 2 * enemy.maxHp + 3 * enemy.threat + 4 * power.value) * wave;
      engine.score += gain;
    } else {
      const raw = enemy.threat * 2;
      retaliation = Math.max(0, raw - Math.floor(engine.player.armor / 10));
      engine.player.hp = Math.max(0, engine.player.hp - retaliation);
      if (raw > 0) {
        engine.player.armor = Math.max(0, engine.player.armor - 1);
      }
    }
    engine.tick += 1;
    record();
    const wave = domain.currentWave(engine.player, engine.kills);
    return { ok: true, lines: [`OK ENGAGE id=${enemy.ident} damage=${damage} killed=${killed ? 1 : 0} hp_left=${enemy.hp} score=${engine.score} hp=${engine.player.hp} ammo=${engine.player.ammo} wave=${wave} retaliation=${retaliation}`] };
  }

  function supply(tokens) {
    const err = checkKeys(tokens, ["kind", "amount"]);
    if (err) {
      return { ok: false, lines: ["ERR " + err] };
    }
    const kind = decodeChoice(tokens.kind, domain.SUPPLY_KEYS);
    const amount = decodeInteger(tokens.amount, 1, 50);
    if (kind.error || amount.error) {
      return { ok: false, lines: ["ERR BAD_ARG"] };
    }
    if (!domain.isAlive(engine.player)) {
      return { ok: false, lines: ["ERR STATE"] };
    }
    const target = domain.supplyTarget(engine.player, kind.value);
    if (engine.player[target.field] + amount.value > target.cap) {
      return { ok: false, lines: ["ERR CAP"] };
    }
    const cost = domain.SUPPLY_PRICES[kind.value] * amount.value;
    if (engine.score < cost) {
      return { ok: false, lines: ["ERR SCORE"] };
    }
    engine.score -= cost;
    engine.player[target.field] += amount.value;
    engine.tick += 1;
    record();
    return { ok: true, lines: [`OK SUPPLY kind=${kind.value} amount=${amount.value} hp=${engine.player.hp} ammo=${engine.player.ammo} armor=${engine.player.armor} score=${engine.score}`] };
  }

  function rollback(tokens) {
    const err = checkKeys(tokens, ["steps"]);
    if (err) {
      return { ok: false, lines: ["ERR " + err] };
    }
    const steps = decodeInteger(tokens.steps, 1, 10);
    if (steps.error) {
      return { ok: false, lines: ["ERR " + steps.error] };
    }
    const state = engine.journal.rollback(steps.value);
    if (state === null) {
      return { ok: false, lines: ["ERR RANGE"] };
    }
    restore(state);
    return { ok: true, lines: [`OK ROLLBACK steps=${steps.value} tick=${engine.tick} score=${engine.score} hp=${engine.player.hp} kills=${engine.kills}`] };
  }

  function report(tokens) {
    const mode = tokens.mode;
    if (mode === "state") {
      if (checkKeys(tokens, ["mode"])) {
        return { ok: false, lines: ["ERR BAD_ARG"] };
      }
      const wave = domain.currentWave(engine.player, engine.kills);
      return { ok: true, lines: [metrics.renderState(engine.player, engine.score,
        engine.kills, wave, engine.tick, engine.registry)] };
    }
    if (mode === "summary") {
      if (checkKeys(tokens, ["mode"])) {
        return { ok: false, lines: ["ERR BAD_ARG"] };
      }
      const line = metrics.renderSummary(engine.player, engine.registry,
        engine.score, engine.kills, engine.tick);
      return { ok: true, lines: [line] };
    }
    if (mode === "filter") {
      const result = buildFilter(engine.registry, tokens);
      return { ok: result.error === null,
        lines: result.error === null ? result.lines : ["ERR " + result.error] };
    }
    return { ok: false, lines: ["ERR BAD_ARG"] };
  }

  engine.handle = function handle(command, tokens) {
    if (command === "INIT") {
      return initialize(tokens);
    }
    if (!engine.initialized) {
      return { ok: false, lines: ["ERR NOT_INIT"] };
    }
    if (command === "SPAWN") {
      return spawn(tokens);
    }
    if (command === "ENGAGE") {
      return engage(tokens);
    }
    if (command === "SUPPLY") {
      return supply(tokens);
    }
    if (command === "ROLLBACK") {
      return rollback(tokens);
    }
    if (command === "REPORT") {
      return report(tokens);
    }
    return { ok: false, lines: ["ERR UNKNOWN_CMD"] };
  };

  return engine;
}

module.exports = { createEngine };
