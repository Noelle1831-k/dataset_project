"use strict";

const lexer = require("./lexer");
const domain = require("./domain");
const { createRegistry } = require("./registry");
const { createJournal } = require("./journal");

const MAX_EXPOSURE = 100;

function createEngine() {
  return {
    mission: domain.createMission(),
    registry: createRegistry(),
    journal: createJournal(),

    initialize(line) {
      lexer.ensureKeys(line, ["difficulty", "wind", "visibility", "ammo", "seed"]);
      const difficulty = lexer.optionalInt(line, "difficulty", 1, 5, 2);
      const wind = lexer.optionalInt(line, "wind", -50, 50, 0);
      const visibility = lexer.optionalInt(line, "visibility", 1, 100, 80);
      const ammo = lexer.optionalInt(line, "ammo", 1, 100, 30);
      const seed = lexer.optionalInt(line, "seed", 0, 999999, 0);
      this.mission = domain.createMission({
        initialized: true,
        difficulty,
        wind,
        visibility,
        ammo,
        seed,
      });
      this.registry = createRegistry();
      this.journal = createJournal();
      return `MISSION difficulty=${difficulty} wind=${wind} visibility=${visibility} ` +
        `ammo=${ammo} seed=${seed} targets=0 status=ACTIVE`;
    },

    addTarget(line) {
      lexer.ensureKeys(line, ["id", "distance", "threat", "priority", "armor"]);
      const ident = lexer.requireText(line, "id", 15);
      if (!domain.validId(ident)) {
        throw new Error("BAD_ARG");
      }
      const distance = lexer.requireInt(line, "distance", 100, 2500);
      const threat = lexer.requireInt(line, "threat", 0, 100);
      const priority = lexer.requireInt(line, "priority", 1, 5);
      const armor = lexer.optionalInt(line, "armor", 0, 20, 1);
      if (!this.mission.initialized) {
        throw new Error("NO_MISSION");
      }
      if (this.mission.status !== domain.MISSION_ACTIVE) {
        throw new Error("MISSION_END");
      }
      if (this.registry.find(ident) !== undefined) {
        throw new Error("DUPLICATE");
      }
      if (this.registry.total() >= 128) {
        throw new Error("FULL");
      }
      const target = domain.buildTarget(ident, distance, threat, priority, armor);
      this.journal.record("TARGET", this.mission, this.registry);
      this.registry.add(target);
      return `TARGET id=${ident} distance=${distance} threat=${threat} ` +
        `priority=${priority} armor=${armor} hp=${target.hp} status=ACTIVE`;
    },

    engage(line) {
      lexer.ensureKeys(line, ["id", "aim"]);
      const ident = lexer.requireText(line, "id", 15);
      const aim = lexer.requireInt(line, "aim", 0, 100);
      if (!this.mission.initialized) {
        throw new Error("NO_MISSION");
      }
      if (this.mission.status !== domain.MISSION_ACTIVE) {
        throw new Error("MISSION_END");
      }
      const target = this.registry.require(ident);
      if (target.status !== domain.ACTIVE) {
        throw new Error("TARGET_DOWN");
      }
      if (this.mission.ammo <= 0) {
        throw new Error("NO_AMMO");
      }
      const accuracy = this.computeAccuracy(target, aim);
      const roll = this.computeDispersion(target);
      const hit = roll < accuracy;
      const head = hit && roll * 5 < accuracy ? 1 : 0;
      this.journal.record("ENGAGE", this.mission, this.registry);
      let damage = 0;
      if (hit) {
        damage = 15 + Math.floor(accuracy / 150) + target.priority * 2;
        if (head === 1) {
          damage += 40;
        }
        target.hp = Math.max(0, target.hp - damage);
        this.mission.hits += 1;
        if (target.hp === 0) {
          target.status = domain.ELIMINATED;
          this.mission.kills += 1;
          this.registry.markEliminated();
          const oneShot = target.shots === 0;
          let reward = target.priority * 150 + target.threat * 5;
          reward += Math.floor(Math.max(0, 2000 - target.distance) / 10);
          reward += oneShot ? 100 : 0;
          this.mission.score += reward;
          if (this.registry.activeCount() === 0) {
            this.mission.score += 500;
            this.mission.status = domain.MISSION_COMPLETED;
          }
        }
      } else {
        this.mission.misses += 1;
        const gain = 6 + Math.floor(target.threat / 10) + this.mission.difficulty * 3;
        this.mission.exposure = Math.min(MAX_EXPOSURE, this.mission.exposure + gain);
        if (this.mission.exposure >= MAX_EXPOSURE) {
          this.mission.status = domain.MISSION_FAILED;
        }
      }
      target.shots += 1;
      target.best = Math.max(target.best, accuracy);
      this.mission.shots += 1;
      this.mission.ammo -= 1;
      return `SHOT id=${ident} hit=${hit ? 1 : 0} head=${head} damage=${damage} ` +
        `hp=${target.hp} status=${domain.targetLabel(target)} ammo=${this.mission.ammo} ` +
        `accuracy=${accuracy} roll=${roll} exposure=${this.mission.exposure} ` +
        `score=${this.mission.score} mission=${domain.missionLabel(this.mission.status)}`;
    },

    computeAccuracy(target, aim) {
      let value = 6000 + aim * 35;
      value -= Math.max(0, target.distance - 300) * 2;
      value -= Math.abs(this.mission.wind) * 40;
      value -= (100 - this.mission.visibility) * 20;
      value -= this.mission.difficulty * 100;
      return Math.max(50, Math.min(9900, value));
    },

    computeDispersion(target) {
      let value = this.mission.seed * 1103515245;
      value += this.mission.shots * 12345;
      value += domain.identChecksum(target.ident) * 7919;
      value += 65537;
      return value % 10000;
    },

    undo(line) {
      lexer.requireNoArgs(line);
      const saved = this.journal.undo();
      this.mission = saved.mission;
      this.registry.restore(saved.items, saved.added, saved.eliminated);
      return `UNDO action=${saved.label} ammo=${this.mission.ammo} ` +
        `score=${this.mission.score} targets=${this.registry.total()} ` +
        `status=${domain.missionLabel(this.mission.status)}`;
    },

    report() {
      if (!this.mission.initialized) {
        throw new Error("NO_MISSION");
      }
      let accuracy = 0;
      if (this.mission.shots > 0) {
        accuracy = Math.floor(this.mission.hits * 10000 / this.mission.shots);
      }
      return `REPORT status=${domain.missionLabel(this.mission.status)} ` +
        `score=${this.mission.score} kills=${this.mission.kills} ` +
        `shots=${this.mission.shots} hits=${this.mission.hits} ` +
        `misses=${this.mission.misses} ammo=${this.mission.ammo} ` +
        `exposure=${this.mission.exposure} active=${this.registry.activeCount()} ` +
        `total=${this.registry.total()} accuracy=${accuracy}`;
    },
  };
}

module.exports = { createEngine };
