"use strict";

const { skill_score } = require("./ranking");

function compute_stats(state) {
  let invested = 0;
  let base = 0;
  let tierBonus = 0;
  let totalRanks = 0;
  let learned = 0;
  const tierCounts = [0, 0, 0, 0, 0, 0];
  for (const skill of state.skills) {
    if (skill.rank <= 0) {
      continue;
    }
    learned += 1;
    totalRanks += skill.rank;
    invested += skill.cost * skill.rank;
    base += skill.power * skill.rank;
    tierBonus += (skill.tier - 1) * 10 * skill.rank;
    tierCounts[skill.tier] += 1;
  }
  let synergy = 0;
  for (let tier = 1; tier <= 5; tier += 1) {
    if (tierCounts[tier] >= 2) {
      synergy += tier * 5;
    }
  }
  const total = base + tierBonus + synergy;
  let efficiency = 0;
  if (invested > 0) {
    efficiency = Math.floor(total * 10000 / invested);
  }
  let bestId = 0;
  let bestScore = -1;
  for (const skill of state.skills) {
    const score = skill_score(skill);
    if (skill.rank > 0 && (score > bestScore ||
        (score === bestScore && skill.skillId < bestId))) {
      bestId = skill.skillId;
      bestScore = score;
    }
  }
  return {
    learned: learned, ranks: totalRanks, invested: invested, power: base,
    tier_bonus: tierBonus, synergy: synergy, total: total,
    efficiency: efficiency, best: bestId
  };
}

function cmd_stats(state, args) {
  if (args.length !== 0) {
    return "ERR ARGS";
  }
  const stats = compute_stats(state);
  return "STATS level=" + state.level + " xp=" + state.xp + " sp=" +
    state.skillPoints + " learned=" + stats.learned + " ranks=" + stats.ranks +
    " invested=" + stats.invested + " power=" + stats.power + " tier_bonus=" +
    stats.tier_bonus + " synergy=" + stats.synergy + " total=" + stats.total +
    " efficiency=" + stats.efficiency + " best=" + stats.best;
}

module.exports = { compute_stats, cmd_stats };
