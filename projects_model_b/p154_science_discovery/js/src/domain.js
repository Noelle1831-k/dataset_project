"use strict";

const FIELD_WEIGHTS = { physics: 5, chemistry: 4, biology: 3, astronomy: 6, geology: 2 };
const STATUS_OPEN = 0;
const STATUS_ACTIVE = 1;
const STATUS_VERIFIED = 2;
const STATUS_REMOVED = 3;
const STATUS_LABELS = ["OPEN", "ACTIVE", "VERIFIED", "REMOVED"];
const VERIFY_SCORE = 2000;
const SAMPLE_CAP = 3000;
const RUN_CAP = 20;

function validField(field) {
    return Object.prototype.hasOwnProperty.call(FIELD_WEIGHTS, field);
}

function fieldWeight(field) {
    return FIELD_WEIGHTS[field] || 0;
}

function createExperiment(ident, field, tier) {
    return {
        ident,
        field,
        tier,
        status: STATUS_OPEN,
        score: 0,
        samples: 0,
        runs: 0,
        revision: 1,
        active: 1,
    };
}

function statusName(status) {
    return STATUS_LABELS[status] || "UNKNOWN";
}

function statusForScore(score) {
    if (score >= VERIFY_SCORE) return STATUS_VERIFIED;
    if (score > 0) return STATUS_ACTIVE;
    return STATUS_OPEN;
}

function applyRun(experiment, amount) {
    const gain = amount * (fieldWeight(experiment.field) + experiment.tier);
    experiment.score += gain;
    experiment.samples += amount;
    experiment.runs += 1;
    experiment.status = statusForScore(experiment.score);
    experiment.revision += 1;
    return gain;
}

module.exports = {
    FIELD_WEIGHTS, STATUS_OPEN, STATUS_ACTIVE, STATUS_VERIFIED, STATUS_REMOVED,
    STATUS_LABELS, VERIFY_SCORE, SAMPLE_CAP, RUN_CAP, validField, fieldWeight,
    createExperiment, statusName, statusForScore, applyRun,
};
