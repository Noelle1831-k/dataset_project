// Domain constants, hero records, status transitions and score invariants.

const CLASSES = ["knight", "rogue", "mage"];
const STATUSES = ["active", "wounded", "fallen"];
const ACTIONS = ["attack", "guard", "search", "rest"];
const SORTS = ["score", "gold", "hp"];
const LIMITS = {
  hp: [1, 9999], atk: [0, 999], def: [0, 999], gold: [0, 9999], floor: [1, 99],
};
const ID_PATTERN = /^[A-Za-z0-9_-]{1,12}$/;

function validId(heroId) {
  return typeof heroId === "string" && ID_PATTERN.test(heroId);
}

function statusFor(hp, maxHp) {
  if (hp <= 0) {
    return "fallen";
  }
  if (hp * 3 <= maxHp) {
    return "wounded";
  }
  return "active";
}

function computeScore(hero) {
  return hero.hp * 3 + hero.atk * 7 + hero.def * 4 + hero.gold * 2
    + hero.floor * 15 + hero.kills * 20 + hero.turns * 5;
}

function makeHero(values) {
  const hero = {
    id: values.hero,
    class: values.class,
    hp: values.hp,
    max_hp: values.hp,
    atk: values.atk,
    def: values.def,
    gold: values.gold,
    floor: values.floor,
    turns: 0,
    kills: 0,
    score: 0,
  };
  return refresh(hero);
}

function refresh(hero) {
  hero.hp = Math.max(0, Math.min(9999, hero.hp));
  hero.status = statusFor(hero.hp, hero.max_hp);
  hero.score = computeScore(hero);
  return hero;
}

function copyHero(hero) {
  return { ...hero };
}

module.exports = {
  ACTIONS, CLASSES, LIMITS, SORTS, STATUSES,
  computeScore, copyHero, makeHero, refresh, statusFor, validId,
};
