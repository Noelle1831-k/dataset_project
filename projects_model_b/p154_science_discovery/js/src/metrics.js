"use strict";

const domain = require("./domain");

function evaluateMetrics(registry) {
    const values = [];
    const states = [0, 0, 0, 0];
    let sum = 0;
    for (const experiment of registry.all()) {
        states[experiment.status] += 1;
        if (experiment.status === domain.STATUS_REMOVED) continue;
        sum += experiment.score;
        values.push(experiment.score);
    }
    const visible = values.length;
    if (visible === 0) {
        return { visible: 0, states, sum: 0, mean: 0, median: 0, p90: 0, max: 0, min: 0, outliers: 0 };
    }
    values.sort((left, right) => left - right);
    const mean = Math.floor(sum / visible);
    const median = values[Math.floor((visible - 1) / 2)];
    const percentIndex = Math.floor((9 * visible + 9) / 10) - 1;
    const p90 = values[percentIndex];
    let outliers = 0;
    if (mean > 0) {
        for (const value of values) {
            if (value > mean * 2) outliers += 1;
        }
    }
    return { visible, states, sum, mean, median, p90, max: values[visible - 1], min: values[0], outliers };
}

function renderReport(stats) {
    const states = stats.states;
    const stateLine = `STATE open=${states[0]} active=${states[1]} verified=${states[2]} removed=${states[3]}`;
    const statLine = `STAT mean=${stats.mean} median=${stats.median} p90=${stats.p90} ` +
        `max=${stats.max} min=${stats.min} sum=${stats.sum} outliers=${stats.outliers}`;
    return [`COUNT ${stats.visible}`, stateLine, statLine];
}

module.exports = { evaluateMetrics, renderReport };
