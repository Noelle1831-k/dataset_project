"use strict";

const { createSniper, createEnemy, breachDamage, applyHit } = require("./domain");
const lexer = require("./lexer");

function createOperationEngine(registry, journal) {
  const engine = {};

  engine.initialize = function initialize(tokens) {
    if (tokens.length !== 3) {
      return "ERR SYNTAX";
    }
    const hpResult = lexer.parseInteger(tokens[1], 1, 9999);
    const tickResult = lexer.parseInteger(tokens[2], 1, 500);
    if (!hpResult.ok || !tickResult.ok) {
      return "ERR BAD_ARG";
    }
    registry.reset(hpResult.value, tickResult.value);
    journal.reset();
    return `OK INIT base_hp=${hpResult.value} max_ticks=${tickResult.value}`;
  };

  engine.register = function register(tokens) {
    if (!registry.inited) {
      return "ERR NOT_INIT";
    }
    if (tokens.length !== 5) {
      return "ERR SYNTAX";
    }
    const idResult = lexer.parseId(tokens[1]);
    if (!idResult.ok) {
      return `ERR ${idResult.error}`;
    }
    const laneResult = lexer.parseInteger(tokens[2], 1, 5);
    if (!laneResult.ok) {
      return "ERR BAD_ARG";
    }
    const rifleResult = lexer.parseRifle(tokens[3]);
    if (!rifleResult.ok) {
      return "ERR BAD_RIFLE";
    }
    const skillResult = lexer.parseInteger(tokens[4], 1, 100);
    if (!skillResult.ok) {
      return "ERR BAD_ARG";
    }
    if (registry.hasId(idResult.value)) {
      return "ERR DUP_ID";
    }
    const sniper = createSniper(idResult.value, laneResult.value,
      rifleResult.value, skillResult.value);
    journal.record(registry);
    registry.addSniper(sniper);
    return `OK REGISTER id=${sniper.ident} lane=${sniper.lane} ` +
      `rifle=${sniper.rifle} ammo=${sniper.ammo} damage=${sniper.damage}`;
  };

  engine.spawn = function spawn(tokens) {
    if (!registry.inited) {
      return "ERR NOT_INIT";
    }
    if (tokens.length !== 6) {
      return "ERR SYNTAX";
    }
    const idResult = lexer.parseId(tokens[1]);
    if (!idResult.ok) {
      return `ERR ${idResult.error}`;
    }
    const laneResult = lexer.parseInteger(tokens[2], 1, 5);
    const hpResult = lexer.parseInteger(tokens[3], 1, 300);
    const speedResult = lexer.parseInteger(tokens[4], 1, 30);
    const rewardResult = lexer.parseInteger(tokens[5], 1, 500);
    if (!laneResult.ok || !hpResult.ok || !speedResult.ok || !rewardResult.ok) {
      return "ERR BAD_ARG";
    }
    if (registry.hasId(idResult.value)) {
      return "ERR DUP_ID";
    }
    const enemy = createEnemy(idResult.value, laneResult.value, hpResult.value,
      speedResult.value, rewardResult.value);
    journal.record(registry);
    registry.addEnemy(enemy);
    return `OK SPAWN id=${enemy.ident} lane=${enemy.lane} hp=${enemy.hp} ` +
      `speed=${enemy.speed} reward=${enemy.reward}`;
  };

  engine.engage = function engage(tokens) {
    if (!registry.inited) {
      return "ERR NOT_INIT";
    }
    if (tokens.length !== 3) {
      return "ERR SYNTAX";
    }
    const sidResult = lexer.parseId(tokens[1]);
    if (!sidResult.ok) {
      return `ERR ${sidResult.error}`;
    }
    const eidResult = lexer.parseId(tokens[2]);
    if (!eidResult.ok) {
      return `ERR ${eidResult.error}`;
    }
    const sniper = registry.getSniper(sidResult.value);
    if (sniper === undefined) {
      return "ERR NOT_FOUND";
    }
    const enemy = registry.getEnemy(eidResult.value);
    if (enemy === undefined) {
      return "ERR NOT_FOUND";
    }
    if (!enemy.active) {
      return "ERR TARGET_DOWN";
    }
    if (sniper.lane !== enemy.lane) {
      return "ERR LANE_MISMATCH";
    }
    if (sniper.ammo <= 0) {
      return "ERR NO_AMMO";
    }
    if (enemy.progress > sniper.rangeLimit) {
      return "ERR OUT_OF_RANGE";
    }
    journal.record(registry);
    sniper.ammo -= 1;
    sniper.shots += 1;
    const hit = applyHit(enemy, sniper.damage);
    if (hit.killed) {
      sniper.kills += 1;
      sniper.score += enemy.reward;
      registry.eliminated += 1;
    }
    return `OK ENGAGE sniper=${sniper.ident} enemy=${enemy.ident} ` +
      `damage=${sniper.damage} hp_left=${hit.remaining} ` +
      `killed=${hit.killed ? 1 : 0} score=${sniper.score} ammo=${sniper.ammo}`;
  };

  engine.step = function step(tokens) {
    if (!registry.inited) {
      return "ERR NOT_INIT";
    }
    if (tokens.length !== 2) {
      return "ERR SYNTAX";
    }
    const tickResult = lexer.parseInteger(tokens[1], 1, 50);
    if (!tickResult.ok) {
      return "ERR BAD_ARG";
    }
    if (registry.ticks + tickResult.value > registry.maxTicks) {
      return "ERR TICK_LIMIT";
    }
    journal.record(registry);
    let breaches = 0;
    for (let tick = 0; tick < tickResult.value; tick += 1) {
      registry.ticks += 1;
      for (const enemy of registry.enemies.values()) {
        if (!enemy.active) {
          continue;
        }
        enemy.progress += enemy.speed;
        if (enemy.progress < 100) {
          continue;
        }
        const damage = breachDamage(enemy);
        registry.baseHp = Math.max(0, registry.baseHp - damage);
        enemy.active = false;
        registry.breached += 1;
        breaches += 1;
      }
    }
    return `OK STEP ticks=${registry.ticks} breaches=${breaches} ` +
      `base_hp=${registry.baseHp} enemies=${registry.activeEnemies().length}`;
  };

  engine.rollback = function rollback(tokens) {
    if (!registry.inited) {
      return "ERR NOT_INIT";
    }
    if (tokens.length !== 2) {
      return "ERR SYNTAX";
    }
    const stepResult = lexer.parseInteger(tokens[1], 1, 200);
    if (!stepResult.ok) {
      return "ERR BAD_ARG";
    }
    if (!journal.rollback(registry, stepResult.value)) {
      return "ERR ROLLBACK_RANGE";
    }
    return `OK ROLLBACK restored=${stepResult.value} ticks=${registry.ticks} ` +
      `snipers=${registry.snipers.size} enemies=${registry.activeEnemies().length}`;
  };

  return engine;
}

module.exports = { createOperationEngine };
