"use strict";

const { SCORE_CAP, classify, thresholdFor } = require("./domain");

function integerMedian(values) {
    const ordered = values.slice().sort((left, right) => left - right);
    const n = ordered.length;
    if (n % 2 === 1) return ordered[Math.floor(n / 2)];
    return Math.floor((ordered[n / 2 - 1] + ordered[n / 2]) / 2);
}

function computeStats(dataset) {
    const values = dataset.values;
    const n = values.length;
    const total = values.reduce((accumulator, value) => accumulator + value, 0);
    const mean = Math.floor(total / n);
    const median = integerMedian(values);
    const deviations = values.map((value) => Math.abs(value - median));
    const mad = integerMedian(deviations);
    const threshold = thresholdFor(dataset.sensitivity);
    const scores = deviations.map((deviation) => {
        const raw = Math.floor(deviation * SCORE_CAP / (mad + 1));
        return Math.min(SCORE_CAP, raw);
    });
    const anomalies = scores.filter((score) => score >= threshold).length;
    const rate = Math.floor(anomalies * SCORE_CAP / n);
    const maxScore = scores.reduce((best, score) => Math.max(best, score), 0);
    const status = classify(maxScore, dataset.sensitivity);
    return { n, mean, median, mad, threshold, scores, anomalies, rate, maxScore, status };
}

function formatReport(dataset, stats) {
    const lines = [
        `REPORT id=${dataset.ident} n=${stats.n} mean=${stats.mean} median=${stats.median} mad=${stats.mad} threshold=${stats.threshold} anomalies=${stats.anomalies} rate=${stats.rate} max_score=${stats.maxScore} status=${stats.status}`,
    ];
    for (let index = 0; index < dataset.values.length; index += 1) {
        const pointStatus = classify(stats.scores[index], dataset.sensitivity);
        lines.push(`POINT index=${index} value=${dataset.values[index]} score=${stats.scores[index]} status=${pointStatus}`);
    }
    return lines;
}

function formatFilterRow(dataset, stats) {
    return `FILTER id=${dataset.ident} name=${dataset.name} n=${stats.n} max_score=${stats.maxScore} rate=${stats.rate} anomalies=${stats.anomalies} status=${stats.status}`;
}

function metricValue(stats, mode) {
    if (mode === "rate") return stats.rate;
    if (mode === "anomalies") return stats.anomalies;
    return stats.maxScore;
}

function formatRankRow(position, dataset, stats, mode) {
    return `RANK position=${position} id=${dataset.ident} name=${dataset.name} by=${mode} value=${metricValue(stats, mode)}`;
}

module.exports = {
    integerMedian, computeStats, formatReport, formatFilterRow, metricValue, formatRankRow,
};
