"use strict";

const domain = require("./domain");
const { createJournal } = require("./journal");
const { createRegistry } = require("./registry");
const lex = require("./lexer");

const REGISTER_KEYS = ["ID", "NAME", "ROLE", "LVL", "XP", "ATTR", "SKILL"];
const INVEST_KEYS = ["ID", "STAT", "PTS"];
const PLAN_KEYS = ["ID", "PATH", "STEPS"];
const ROLLBACK_KEYS = ["ID"];
const STATS = ["attr", "skill"];

function createEngine() {
  const registry = createRegistry();
  const journal = createJournal();

  function register(fields) {
    lex.requireKeys(fields, REGISTER_KEYS);
    const cid = lex.readWord(fields, "ID", 1, 8);
    const name = lex.readWord(fields, "NAME", 1, 12);
    const role = lex.readEnum(fields, "ROLE", domain.ROLES, "BAD_ROLE");
    const lvl = lex.readInt(fields, "LVL", domain.LIMITS.levelLow, domain.LIMITS.levelHigh);
    const xp = lex.readInt(fields, "XP", domain.LIMITS.xpLow, domain.LIMITS.xpHigh, {
      required: false,
      default: 0,
    });
    const attr = lex.readInt(fields, "ATTR", domain.LIMITS.attrLow, domain.LIMITS.attrHigh);
    const skill = lex.readInt(fields, "SKILL", domain.LIMITS.skillLow, domain.LIMITS.skillHigh);
    const hero = domain.createCharacter(cid, name, role, lvl, xp, attr, skill);
    registry.add(hero);
    return [
      `OK REGISTERED id=${cid} name=${name} role=${role} lvl=${lvl} ` +
        `power=${hero.power()} tier=${hero.tier()} pool=${hero.pool}`,
    ];
  }

  function invest(fields) {
    lex.requireKeys(fields, INVEST_KEYS);
    const cid = lex.readWord(fields, "ID", 1, 8);
    const stat = lex.readEnum(fields, "STAT", STATS, "BAD_STAT");
    const pts = lex.readInt(fields, "PTS", 1, 1000);
    const hero = registry.get(cid);
    if (pts > hero.pool) {
      return lex.fail("NO_POINTS");
    }
    journal.record(cid, hero.snapshot());
    if (stat === "attr") {
      hero.attr += pts;
    } else {
      hero.skill += pts;
    }
    hero.pool -= pts;
    registry.noteMutation();
    return [
      `OK INVEST id=${cid} stat=${stat} pts=${pts} attr=${hero.attr} ` +
        `skill=${hero.skill} power=${hero.power()} pool=${hero.pool}`,
    ];
  }

  function plan(fields) {
    lex.requireKeys(fields, PLAN_KEYS);
    const cid = lex.readWord(fields, "ID", 1, 8);
    const path = lex.readEnum(fields, "PATH", domain.PATHS, "BAD_PATH");
    const steps = lex.readInt(fields, "STEPS", 1, 6, { required: false, default: 3 });
    const hero = registry.get(cid);
    if (hero.pool <= 0) {
      return lex.fail("NO_POINTS");
    }
    const attrPct = domain.PATH_TABLE[path][0];
    const base = Math.floor(hero.pool / steps);
    const extra = hero.pool % steps;
    let attrTotal = 0;
    let skillTotal = 0;
    const lines = [`OK PLAN id=${cid} path=${path} steps=${steps} pool=${hero.pool}`];
    for (let index = 0; index < steps; index += 1) {
      const budget = base + (index < extra ? 1 : 0);
      const gainAttr = Math.floor((budget * attrPct) / 100);
      const gainSkill = budget - gainAttr;
      attrTotal += gainAttr;
      skillTotal += gainSkill;
      const projected = domain.powerOf(
        hero.role,
        hero.attr + attrTotal,
        hero.skill + skillTotal,
        hero.lvl,
        hero.xp
      );
      lines.push(`STEP n=${index + 1} attr=${gainAttr} skill=${gainSkill} power=${projected}`);
    }
    lines.push(`END PLAN steps=${steps} attr_total=${attrTotal} skill_total=${skillTotal}`);
    return lines;
  }

  function rollback(fields) {
    lex.requireKeys(fields, ROLLBACK_KEYS);
    const cid = lex.readWord(fields, "ID", 1, 8);
    const hero = registry.get(cid);
    const snapshot = journal.replay(cid);
    if (snapshot === null) {
      return lex.fail("EMPTY_JOURNAL");
    }
    hero.restore(snapshot);
    registry.noteMutation();
    return [
      `OK ROLLBACK id=${cid} attr=${hero.attr} skill=${hero.skill} ` +
        `power=${hero.power()} pool=${hero.pool} depth=${journal.depth(cid)}`,
    ];
  }

  return { registry, journal, register, invest, plan, rollback };
}

module.exports = { createEngine };
