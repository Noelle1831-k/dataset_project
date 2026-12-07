"use strict";

const {
  ARMORS,
  CRAFT_UNIT_COST,
  TACTICS,
  WEAPONS,
  attackPower,
  createHunter,
  huntRewards,
  rankAfterHunt,
  tierName,
} = require("./domain");
const { literal, parseId, parseInteger, protocolError, requireKeys } = require("./lexer");

function createOperationEngine(repository, journal) {
  return {
    register(args) {
      requireKeys(args, ["id", "weapon", "armor", "rank"]);
      const hunterId = parseId(args.id);
      const weapon = literal(args.weapon, Object.keys(WEAPONS));
      const armor = literal(args.armor, Object.keys(ARMORS));
      const rank = parseInteger(args.rank, 0, 5);
      if (repository.hasHunter(hunterId)) {
        throw protocolError("DUP_ID");
      }
      const hunter = createHunter(hunterId, weapon, armor, rank);
      repository.addHunter(hunter);
      return [
        `REGISTER ${hunterId} OK weapon=${weapon} armor=${armor} rank=${rank} score=0 coins=${hunter.coins}`,
      ];
    },

    hunt(args) {
      requireKeys(args, ["id", "monster", "tactic"]);
      const hunterId = parseId(args.id);
      const monsterId = parseId(args.monster);
      const tactic = literal(args.tactic, Object.keys(TACTICS));
      const hunter = repository.getHunter(hunterId);
      if (hunter === undefined) {
        throw protocolError("NO_HUNTER");
      }
      const monster = repository.getMonster(monsterId);
      if (monster === undefined) {
        throw protocolError("NO_MONSTER");
      }
      const attack = attackPower(hunter, tactic);
      const rewards = huntRewards(hunter, monster, tactic);
      journal.record(hunter, "HUNT", rewards.scoreGain);
      hunter.score += rewards.scoreGain;
      hunter.coins += rewards.coinGain;
      hunter.hunts += 1;
      hunter.rank = rankAfterHunt(hunter.rank, hunter.hunts);
      const outcome = rewards.won ? "WIN" : "LOSS";
      return [
        `HUNT ${hunterId} ${outcome} monster=${monsterId} attack=${attack} threat=${monster.threat} gain=${rewards.scoreGain} score=${hunter.score} coins=${hunter.coins} hunts=${hunter.hunts} rank=${hunter.rank}`,
      ];
    },

    craft(args) {
      requireKeys(args, ["id", "slot", "tier"]);
      const hunterId = parseId(args.id);
      const slot = literal(args.slot, ["weapon", "armor"]);
      const tier = parseInteger(args.tier, 1, 5);
      const hunter = repository.getHunter(hunterId);
      if (hunter === undefined) {
        throw protocolError("NO_HUNTER");
      }
      const current =
        slot === "weapon" ? WEAPONS[hunter.weapon] : ARMORS[hunter.armor];
      if (tier <= current) {
        throw protocolError("TIER");
      }
      const cost = (tier - current) * CRAFT_UNIT_COST;
      if (hunter.coins < cost) {
        throw protocolError("COINS");
      }
      journal.record(hunter, "CRAFT");
      hunter.coins -= cost;
      if (slot === "weapon") {
        hunter.weapon = tierName(WEAPONS, tier);
      } else {
        hunter.armor = tierName(ARMORS, tier);
      }
      return [
        `CRAFT ${hunterId} OK slot=${slot} tier=${tier} cost=${cost} coins=${hunter.coins}`,
      ];
    },

    rollback(args) {
      requireKeys(args, ["id", "steps"]);
      const hunterId = parseId(args.id);
      const steps = parseInteger(args.steps, 1, 1000);
      const hunter = repository.getHunter(hunterId);
      if (hunter === undefined) {
        throw protocolError("NO_HUNTER");
      }
      const result = journal.rollback(hunter, steps);
      return [
        `ROLLBACK ${hunterId} OK steps=${result.actual} removed=${result.removed} weapon=${hunter.weapon} armor=${hunter.armor} rank=${hunter.rank} hunts=${hunter.hunts} score=${hunter.score} coins=${hunter.coins}`,
      ];
    },
  };
}

module.exports = { createOperationEngine };
