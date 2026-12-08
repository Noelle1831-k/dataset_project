// Stateful turn policies, validation gates and journaled mutations.

const { ACTIONS, CLASSES, LIMITS, makeHero, refresh, validId } = require("./domain");
const { normalized, toInt } = require("./lexer");

function createOperationEngine(registry, journal) {
  function register(values, heroId) {
    if (!validId(heroId) || !Object.prototype.hasOwnProperty.call(values, "class")) {
      return "ERR ARGS";
    }
    const heroClass = normalized(values["class"]);
    if (!CLASSES.includes(heroClass)) {
      return "ERR CLASS";
    }
    const fields = {};
    for (const key of Object.keys(LIMITS)) {
      if (!Object.prototype.hasOwnProperty.call(values, key)) {
        return "ERR ARGS";
      }
      const number = toInt(values[key], LIMITS[key][0], LIMITS[key][1]);
      if (number === null) {
        return "ERR ARGS";
      }
      fields[key] = number;
    }
    fields.hero = heroId;
    fields["class"] = heroClass;
    const hero = makeHero(fields);
    if (!registry.add(hero)) {
      return "ERR DUP_ID";
    }
    return "OK REGISTER id=" + heroId + " score=" + hero.score;
  }

  function apply(hero, action, power) {
    if (action === "attack") {
      const threat = hero.floor * 8 + 20;
      const strike = hero.atk + power;
      if (strike >= threat) {
        hero.kills += 1;
        hero.gold += 8 + hero.floor;
        return "win";
      }
      const damage = Math.floor((threat - strike) / 2) + 1;
      hero.hp -= damage;
      hero.gold = Math.max(0, hero.gold - Math.floor(damage / 2));
      return hero.hp === 0 ? "down" : "hurt";
    }
    if (action === "guard") {
      hero.hp = Math.min(hero.max_hp, hero.hp + hero.def + Math.floor(power / 2) + 2);
      return "guard";
    }
    if (action === "search") {
      hero.gold += power * 3 + hero.floor * 2 + 5;
      const trap = power < 8 ? 0 : Math.floor((power - 8) / 2) + 1;
      hero.hp -= trap;
      return hero.hp === 0 ? "down" : (trap === 0 ? "loot" : "trap");
    }
    hero.hp = Math.min(hero.max_hp, hero.hp + 4 + power);
    return "rest";
  }

  function act(values, heroId) {
    const action = normalized(values.action || "");
    const power = toInt(values.power || "", 0, 99);
    if (!ACTIONS.includes(action)) {
      return "ERR ACTION";
    }
    if (power === null) {
      return "ERR ARGS";
    }
    const hero = registry.get(heroId);
    if (hero === undefined) {
      return "ERR NOTFOUND";
    }
    if (hero.status === "fallen") {
      return "ERR DEAD";
    }
    journal.record(hero);
    hero.turns += 1;
    const result = apply(hero, action, power);
    refresh(hero);
    registry.replace(hero);
    registry.noteAction();
    return "OK ACT id=" + heroId + " action=" + action + " result=" + result
      + " hp=" + hero.hp + " gold=" + hero.gold + " score=" + hero.score;
  }

  function rollback(heroId, steps) {
    if (steps === null) {
      return "ERR ARGS";
    }
    if (registry.get(heroId) === undefined) {
      return "ERR NOTFOUND";
    }
    const snapshot = journal.replay(heroId, steps);
    if (snapshot === null) {
      return "ERR HISTORY";
    }
    registry.replace(snapshot);
    registry.noteRollback();
    const restored = registry.get(heroId);
    return "OK ROLLBACK id=" + heroId + " steps=" + steps
      + " score=" + restored.score + " turns=" + restored.turns;
  }

  return { act, register, rollback };
}

module.exports = { createOperationEngine };
