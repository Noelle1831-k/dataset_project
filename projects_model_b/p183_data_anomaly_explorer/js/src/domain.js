"use strict";

const SCORE_CAP = 10000;
const MAX_POINTS = 32;
const MAX_DATASETS = 64;
const VALUE_MIN = 0;
const VALUE_MAX = 1000000;
const STATUS_NORMAL = "NORMAL";
const STATUS_ANOMALOUS = "ANOMALOUS";

class Dataset {
    constructor(ident, name, values, sensitivity) {
        this.ident = ident;
        this.name = name;
        this.values = values.slice();
        this.sensitivity = sensitivity;
    }
}

function buildDataset(ident, name, values, sensitivity) {
    if (!ident || !name) throw new Error("BAD_ARG");
    if (values.length < 1 || values.length > MAX_POINTS) throw new Error("BAD_ARG");
    if (values.some((value) => value < VALUE_MIN || value > VALUE_MAX)) {
        throw new Error("BAD_ARG");
    }
    if (!Number.isInteger(sensitivity) || sensitivity < 1 || sensitivity > 100) {
        throw new Error("BAD_ARG");
    }
    return new Dataset(ident, name, values, sensitivity);
}

function cloneDataset(dataset) {
    return new Dataset(dataset.ident, dataset.name, dataset.values, dataset.sensitivity);
}

function thresholdFor(sensitivity) {
    return Math.floor(SCORE_CAP / sensitivity);
}

function classify(score, sensitivity) {
    return score >= thresholdFor(sensitivity) ? STATUS_ANOMALOUS : STATUS_NORMAL;
}

module.exports = {
    SCORE_CAP, MAX_POINTS, MAX_DATASETS, VALUE_MIN, VALUE_MAX,
    STATUS_NORMAL, STATUS_ANOMALOUS,
    Dataset, buildDataset, cloneDataset, thresholdFor, classify,
};
