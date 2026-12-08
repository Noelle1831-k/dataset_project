"use strict";

const {
  ProtocolError, BAD_ARG, BAD_RANGE, allowOnly, floorDiv, requiredInt, textArg,
} = require("./lexer");
const {
  MAX_GOLD, buildTerritory, combatDefense, defenseBp, trainCost,
} = require("./domain");
const { createRegistry } = require("./registry");
const { createJournal } = require("./journal");

function createOperationEngine() {
  const registry = createRegistry();
  const journal = createJournal();
  let turn = 0;

  function init(args) {
    allowOnly(args, []);
    registry.clear();
    journal.clear();
    turn = 0;
    return "OK INIT turn=0 territories=0";
  }

  function register(args) {
    const territory = buildTerritory(args);
    if (registry.has(territory.tid)) {
      throw new ProtocolError("DUPLICATE", territory.tid);
    }
    journal.capture(registry, turn);
    registry.add(territory);
    return `OK REGISTER id=${territory.tid} owner=${territory.owner} `
      + `terrain=${territory.terrain} turn=${turn} total=${registry.count()}`;
  }

  function mobilize(args) {
    allowOnly(args, ["id", "mode", "troops"]);
    const tid = textArg(args, "id");
    if (!Object.prototype.hasOwnProperty.call(args, "mode")) {
      throw new ProtocolError(BAD_ARG, "missing mode");
    }
    const mode = args.mode;
    const territory = registry.require(tid);
    if (mode === "train") {
      const amount = requiredInt(args, "troops", 1, 100000);
      const cost = amount * trainCost(territory.terrain);
      if (territory.gold < cost) {
        throw new ProtocolError(BAD_ARG, "insufficient gold");
      }
      if (territory.troops + amount > 1000000) {
        throw new ProtocolError(BAD_RANGE, "troop cap");
      }
      journal.capture(registry, turn);
      territory.gold -= cost;
      territory.troops += amount;
      return `OK MOBILIZE id=${tid} mode=train troops=${territory.troops} `
        + `gold=${territory.gold} cost=${cost} turn=${turn}`;
    }
    if (mode === "fortify") {
      allowOnly(args, ["id", "mode"]);
      if (territory.fort >= 5) {
        throw new ProtocolError(BAD_ARG, "fort cap");
      }
      const cost = (territory.fort + 1) * 400;
      if (territory.gold < cost) {
        throw new ProtocolError(BAD_ARG, "insufficient gold");
      }
      journal.capture(registry, turn);
      territory.fort += 1;
      territory.gold -= cost;
      return `OK MOBILIZE id=${tid} mode=fortify fort=${territory.fort} `
        + `gold=${territory.gold} cost=${cost} turn=${turn}`;
    }
    if (mode === "develop") {
      allowOnly(args, ["id", "mode"]);
      if (territory.develop >= 5) {
        throw new ProtocolError(BAD_ARG, "develop cap");
      }
      const cost = (territory.develop + 1) * 600;
      if (territory.gold < cost) {
        throw new ProtocolError(BAD_ARG, "insufficient gold");
      }
      journal.capture(registry, turn);
      territory.develop += 1;
      territory.income += 150;
      territory.gold -= cost;
      return `OK MOBILIZE id=${tid} mode=develop develop=${territory.develop} `
        + `income=${territory.income} gold=${territory.gold} cost=${cost} turn=${turn}`;
    }
    throw new ProtocolError(BAD_ARG, "mode " + mode);
  }

  function applyIncome() {
    for (const territory of registry.allItems()) {
      territory.gold = Math.min(MAX_GOLD, territory.gold + territory.income);
    }
  }

  function march(args) {
    allowOnly(args, ["from", "to", "troops"]);
    const sourceId = textArg(args, "from");
    const targetId = textArg(args, "to");
    const committed = requiredInt(args, "troops", 1, 1000000);
    if (sourceId === targetId) {
      throw new ProtocolError(BAD_ARG, "same territory");
    }
    const source = registry.require(sourceId);
    const target = registry.require(targetId);
    if (source.owner === target.owner) {
      throw new ProtocolError(BAD_ARG, "friendly territory");
    }
    if (committed > source.troops) {
      throw new ProtocolError(BAD_RANGE, "committed");
    }
    journal.capture(registry, turn);
    const attackPower = committed * 100;
    const defendPower = floorDiv(
      combatDefense(target) * defenseBp(target.terrain), 10000);
    source.troops -= committed;
    let result;
    let tail;
    if (attackPower > defendPower) {
      const losses = floorDiv(
        defendPower * committed, attackPower + defendPower);
      const survivors = committed - losses;
      target.owner = source.owner;
      target.troops = survivors;
      target.defense = floorDiv(target.defense, 2);
      target.fort = Math.max(0, target.fort - 1);
      result = "WIN";
      tail = `survivors=${survivors} captured=1`;
    } else {
      const defenderLoss = floorDiv(
        attackPower * target.troops, defendPower + attackPower);
      target.troops = Math.max(0, target.troops - defenderLoss);
      target.defense = Math.max(0, target.defense - floorDiv(defenderLoss, 4));
      result = "REPEL";
      tail = `defender_loss=${defenderLoss} captured=0`;
    }
    turn += 1;
    applyIncome();
    return `OK MARCH result=${result} from=${sourceId} to=${targetId} `
      + `committed=${committed} ${tail} turn=${turn}`;
  }

  function inspect(args) {
    allowOnly(args, ["id"]);
    return registry.require(textArg(args, "id"));
  }

  function rollback(args) {
    allowOnly(args, ["n"]);
    const frame = journal.undo(args);
    if (frame === null) {
      throw new ProtocolError("NO_HISTORY", "rollback");
    }
    registry.restore(frame.items);
    turn = frame.turn;
    return `OK ROLLBACK turn=${turn} territories=${registry.count()}`;
  }

  return { registry, init, register, mobilize, march, inspect, rollback };
}

module.exports = { createOperationEngine };
