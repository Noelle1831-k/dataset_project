"use strict";

const lexer = require("./lexer");
const domain = require("./domain");

function createOperationEngine(registry, journal) {
  return {
    registry,
    journal,

    stateError() {
      return this.registry.ready() ? null : "ERR STATE";
    },

    handleInit(args) {
      if (this.registry.ready()) {
        return ["ERR STATE"];
      }
      const stray = lexer.rejectUnknown(args, ["districts", "budget"]);
      if (stray !== undefined) {
        return ["ERR SYNTAX " + stray];
      }
      const d = lexer.requireInt(args, "districts", 2, domain.MAX_DISTRICTS);
      if (!d.ok) {
        return [d.code];
      }
      const b = lexer.requireInt(args, "budget", 0, domain.MAX_BUDGET);
      if (!b.ok) {
        return [b.code];
      }
      this.registry.bind(domain.createCampaign(d.value, b.value));
      const camp = this.registry.campaign;
      return ["OK INIT districts=" + camp.districts + " budget=" + camp.budget + " turn=" + camp.turn];
    },

    handleRecruit(args) {
      const state = this.stateError();
      if (state !== null) {
        return [state];
      }
      const stray = lexer.rejectUnknown(args, ["id", "skill", "stealth"]);
      if (stray !== undefined) {
        return ["ERR SYNTAX " + stray];
      }
      const ident = lexer.requireId(args);
      if (!ident.ok) {
        return [ident.code];
      }
      const skill = lexer.requireInt(args, "skill", domain.MIN_STAT, domain.MAX_STAT);
      if (!skill.ok) {
        return [skill.code];
      }
      const stealth = lexer.requireInt(args, "stealth", domain.MIN_STAT, domain.MAX_STAT);
      if (!stealth.ok) {
        return [stealth.code];
      }
      if (this.registry.has(ident.value)) {
        return ["ERR DUPLICATE " + ident.value];
      }
      this.journal.capture(this.registry);
      const vig = domain.createVigilante(ident.value, skill.value, stealth.value);
      this.registry.add(vig);
      return ["OK RECRUIT id=" + vig.vid + " skill=" + vig.skill + " stealth=" + vig.stealth +
        " weapon=" + vig.weapon + " score=" + vig.score + " heat=" + vig.heat];
    },

    handleDeploy(args) {
      const state = this.stateError();
      if (state !== null) {
        return [state];
      }
      const camp = this.registry.campaign;
      const stray = lexer.rejectUnknown(args, ["id", "district", "threat"]);
      if (stray !== undefined) {
        return ["ERR SYNTAX " + stray];
      }
      const ident = lexer.requireId(args);
      if (!ident.ok) {
        return [ident.code];
      }
      const district = lexer.requireInt(args, "district", 1, camp.districts);
      if (!district.ok) {
        return [district.code];
      }
      const threat = lexer.requireInt(args, "threat", 1, 10);
      if (!threat.ok) {
        return [threat.code];
      }
      const vig = this.registry.get(ident.value);
      if (vig === undefined) {
        return ["ERR NOTFOUND " + ident.value];
      }
      if (vig.heat >= domain.HEAT_LOCKDOWN) {
        return ["ERR ALERT " + vig.vid + " heat=" + vig.heat];
      }
      this.journal.capture(this.registry);
      const margin = domain.effective(vig) - threat.value * 4;
      let gained = 0;
      let outcome = "";
      if (margin > 0) {
        gained = 5 + margin * 2;
        if (threat.value >= 7) {
          gained += 4;
        }
        outcome = "WIN";
        vig.captures += 1;
        camp.budget += 12 + threat.value * 2;
        domain.addHeat(vig, threat.value * 2);
      } else if (margin === 0) {
        gained = threat.value;
        outcome = "HOLD";
        camp.budget += 4;
        domain.addHeat(vig, threat.value * 2);
      } else {
        const lost = Math.min(-margin, vig.score);
        gained = -lost;
        outcome = "LOSS";
        camp.budget = Math.max(0, camp.budget - Math.min(camp.budget, threat.value));
        domain.addHeat(vig, threat.value * 3);
      }
      domain.addScore(vig, gained);
      vig.deployments += 1;
      camp.turn += 1;
      return ["OK DEPLOY id=" + vig.vid + " outcome=" + outcome + " district=" + district.value +
        " threat=" + threat.value + " gained=" + gained + " score=" + vig.score +
        " heat=" + vig.heat + " budget=" + camp.budget + " alert=" + domain.alertLabel(vig)];
    },

    handleUpgrade(args) {
      const state = this.stateError();
      if (state !== null) {
        return [state];
      }
      const stray = lexer.rejectUnknown(args, ["id", "track", "points"]);
      if (stray !== undefined) {
        return ["ERR SYNTAX " + stray];
      }
      const ident = lexer.requireId(args);
      if (!ident.ok) {
        return [ident.code];
      }
      const track = lexer.requireTrack(args, domain.TRACKS);
      if (!track.ok) {
        return [track.code];
      }
      const points = lexer.requireInt(args, "points", 1, 5);
      if (!points.ok) {
        return [points.code];
      }
      const vig = this.registry.get(ident.value);
      if (vig === undefined) {
        return ["ERR NOTFOUND " + ident.value];
      }
      const value = domain.trackValue(vig, track.value) + points.value;
      if (value > domain.TRACK_CAP[track.value]) {
        return ["ERR LIMIT " + track.value];
      }
      const cost = domain.UPGRADE_COST[track.value] * points.value;
      const camp = this.registry.campaign;
      if (cost > camp.budget) {
        return ["ERR BUDGET need=" + cost + " have=" + camp.budget];
      }
      this.journal.capture(this.registry);
      domain.setTrack(vig, track.value, value);
      camp.budget -= cost;
      return ["OK UPGRADE id=" + vig.vid + " track=" + track.value + " value=" + value +
        " cost=" + cost + " budget=" + camp.budget];
    },

    handleRollback(args) {
      const stray = lexer.rejectUnknown(args, ["steps"]);
      if (stray !== undefined) {
        return ["ERR SYNTAX " + stray];
      }
      const steps = lexer.requireInt(args, "steps", 1, 64);
      if (!steps.ok) {
        return [steps.code];
      }
      if (!this.registry.ready()) {
        return ["ERR STATE"];
      }
      const result = this.journal.replay(this.registry, steps.value);
      if (!result.ok) {
        return [result.code];
      }
      return ["OK ROLLBACK steps=" + steps.value + " restored=" + result.turn + " turn=" + result.turn];
    }
  };
}

module.exports = { createOperationEngine };
