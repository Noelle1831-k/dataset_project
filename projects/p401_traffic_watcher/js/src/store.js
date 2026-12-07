"use strict";

const MAX_SEGMENTS = 128;

function scoreStatus(score) {
    if (score < 2500) {
        return "FREE";
    }
    if (score < 5000) {
        return "MODERATE";
    }
    if (score < 7500) {
        return "HEAVY";
    }
    return "SEVERE";
}

function computeScore(lanes, volume, occupancy, incidents) {
    const capacity = lanes * 1800;
    let flow = Math.floor((volume * 10000) / capacity);
    if (flow > 10000) {
        flow = 10000;
    }
    let base = Math.floor((2 * flow + 3 * occupancy) / 5);
    let score = base + incidents * 500;
    if (score > 10000) {
        score = 10000;
    }
    return score;
}

function computeDelay(lengthM, speedKmh, score) {
    const numerator = lengthM * 36 * score;
    const denominator = speedKmh * 100000;
    return Math.floor(numerator / denominator);
}

class Segment {
    constructor(sid, name, lanes, length, speed, volume, occupancy, incidents) {
        this.sid = sid;
        this.name = name;
        this.lanes = lanes;
        this.length = length;
        this.speed = speed;
        this.volume = volume === undefined ? 0 : volume;
        this.occupancy = occupancy === undefined ? 0 : occupancy;
        this.incidents = incidents === undefined ? 0 : incidents;
        this.score = 0;
        this.status = "FREE";
        this.delay = 0;
    }

    refresh() {
        this.score = computeScore(this.lanes, this.volume, this.occupancy, this.incidents);
        this.status = scoreStatus(this.score);
        this.delay = computeDelay(this.length, this.speed, this.score);
    }
}

class Store {
    constructor() {
        this.segments = new Map();
    }

    count() {
        return this.segments.size;
    }

    get(sid) {
        return this.segments.get(sid);
    }

    has(sid) {
        return this.segments.has(sid);
    }

    add(segment) {
        if (this.segments.size >= MAX_SEGMENTS) {
            return false;
        }
        this.segments.set(segment.sid, segment);
        return true;
    }

    remove(sid) {
        if (!this.segments.has(sid)) {
            return false;
        }
        this.segments.delete(sid);
        return true;
    }

    allSegments() {
        return Array.from(this.segments.values());
    }

    snapshot() {
        const copies = [];
        for (const item of this.segments.values()) {
            const copy = new Segment(item.sid, item.name, item.lanes, item.length,
                item.speed, item.volume, item.occupancy, item.incidents);
            copy.score = item.score;
            copy.status = item.status;
            copy.delay = item.delay;
            copies.push(copy);
        }
        return copies;
    }

    restore(snapshot) {
        this.segments = new Map();
        for (const item of snapshot) {
            this.segments.set(item.sid, item);
        }
    }
}

module.exports = {
    MAX_SEGMENTS,
    scoreStatus,
    computeScore,
    computeDelay,
    Segment,
    Store,
};
