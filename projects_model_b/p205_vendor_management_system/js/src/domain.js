"use strict";

const MAX_NAME = 32;
const MAX_CATEGORY = 20;
const MAX_ID = 20;
const SPEND_MAX = 10000000;
const SCORE_MAX = 100;
const TIER_MIN = 1;
const TIER_MAX = 4;

const STATUS_ACTIVE = "ACTIVE";
const STATUS_PROBATION = "PROBATION";
const STATUS_SUSPENDED = "SUSPENDED";
const ALL_STATUS = [STATUS_ACTIVE, STATUS_PROBATION, STATUS_SUSPENDED];
const TIER_RISK = { 1: 5, 2: 12, 3: 20, 4: 30 };
const UPDATE_FIELDS = ["name", "tier", "category", "spend", "status", "reason"];

function createVendor(vid, name, tier, category, spend, seq) {
  return {
    vid: vid,
    name: name,
    tier: tier,
    category: category,
    spend: spend,
    status: STATUS_ACTIVE,
    scores: [],
    seq: seq,
    perf: function () {
      if (this.scores.length === 0) return 0;
      let total = 0;
      for (let index = 0; index < this.scores.length; index += 1) {
        total += this.scores[index];
      }
      return Math.floor(total / this.scores.length);
    },
    risk: function () {
      let spendIndex = Math.floor(this.spend / 50000);
      if (spendIndex > 30) spendIndex = 30;
      const penalty = Math.floor((SCORE_MAX - this.perf()) / 4);
      const raw = TIER_RISK[this.tier] + spendIndex + penalty;
      return raw > 100 ? 100 : raw;
    },
    copy: function () {
      const clone = createVendor(this.vid, this.name, this.tier, this.category, this.spend, this.seq);
      clone.status = this.status;
      clone.scores = this.scores.slice(0);
      return clone;
    },
  };
}

function validStatus(text) {
  return ALL_STATUS.indexOf(text) >= 0;
}

function statusRank(status) {
  if (status === STATUS_ACTIVE) return 0;
  if (status === STATUS_PROBATION) return 1;
  return 2;
}

function checkRatingPolicy(status) {
  if (status === STATUS_SUSPENDED) return "POLICY";
  return null;
}

function nextStatus(current, score, spend, scores) {
  let lowCount = 0;
  for (let index = 0; index < scores.length; index += 1) {
    if (scores[index] < 40) lowCount += 1;
  }
  if (lowCount >= 2 && spend >= 100000) return STATUS_SUSPENDED;
  if (score < 40) return STATUS_PROBATION;
  if (current === STATUS_PROBATION && score >= 60) return STATUS_ACTIVE;
  return current;
}

module.exports = {
  MAX_NAME, MAX_CATEGORY, MAX_ID, SPEND_MAX, SCORE_MAX, TIER_MIN, TIER_MAX,
  STATUS_ACTIVE, STATUS_PROBATION, STATUS_SUSPENDED, ALL_STATUS, TIER_RISK,
  UPDATE_FIELDS, createVendor, validStatus, statusRank, checkRatingPolicy, nextStatus,
};
