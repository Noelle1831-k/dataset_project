"use strict";

const SECTORS = ["civil", "defense", "research", "infra"];
const SECTOR_WEIGHTS = { civil: 0, defense: 3, research: 2, infra: 1 };
const SECTOR_MULTS = { civil: 9500, defense: 11000, research: 10500, infra: 9000 };
const STATUS_PENDING = "pending";
const STATUS_ACTIVE = "active";
const STATUS_COMPLETE = "complete";

function createPlan(pid, sector, priority, cost) {
  return { pid, sector, priority, cost, progress: 0, spent: 0 };
}

function validToken(text, limit) {
  if (!text || text.length > limit) {
    return false;
  }
  for (const ch of text) {
    const code = ch.charCodeAt(0);
    const lower = code >= 97 && code <= 122;
    const digit = code >= 48 && code <= 57;
    if (!lower && !digit && ch !== "_") {
      return false;
    }
  }
  return true;
}

function validSector(sector) {
  return Object.prototype.hasOwnProperty.call(SECTOR_WEIGHTS, sector);
}

function planStatus(plan) {
  if (plan.progress >= plan.cost) {
    return STATUS_COMPLETE;
  }
  if (plan.progress > 0) {
    return STATUS_ACTIVE;
  }
  return STATUS_PENDING;
}

function ratioBp(plan) {
  return Math.floor((plan.progress * 10000) / plan.cost);
}

function scorePlan(plan) {
  const multiplier = 12 + plan.priority * 3 + SECTOR_WEIGHTS[plan.sector];
  return Math.floor((ratioBp(plan) * multiplier) / 100);
}

function gradeFor(score) {
  if (score >= 2200) return "A";
  if (score >= 1600) return "B";
  if (score >= 1000) return "C";
  if (score >= 500) return "D";
  return "F";
}

function effectiveGain(amount, sector) {
  const gain = Math.floor((amount * SECTOR_MULTS[sector]) / 10000);
  return gain < 1 ? 1 : gain;
}

module.exports = {
  SECTORS, SECTOR_WEIGHTS, SECTOR_MULTS,
  STATUS_PENDING, STATUS_ACTIVE, STATUS_COMPLETE,
  createPlan, validToken, validSector, planStatus, ratioBp, scorePlan,
  gradeFor, effectiveGain
};
