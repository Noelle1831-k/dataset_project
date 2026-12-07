"use strict";

function compareIds(left, right) {
    if (left < right) {
        return -1;
    }
    if (left > right) {
        return 1;
    }
    return 0;
}

class Store {
    constructor() {
        this.clips = {};
        this.history = [];
        this.count = 0;
    }

    get(clipId) {
        if (!Object.prototype.hasOwnProperty.call(this.clips, clipId)) {
            return null;
        }
        return this.clips[clipId];
    }

    has(clipId) {
        return Object.prototype.hasOwnProperty.call(this.clips, clipId);
    }

    put(clip) {
        if (!this.has(clip.id)) {
            this.count += 1;
        }
        this.clips[clip.id] = clip;
    }

    remove(clipId) {
        if (!this.has(clipId)) {
            return false;
        }
        delete this.clips[clipId];
        this.count -= 1;
        return true;
    }

    allClips() {
        const result = [];
        for (const key of Object.keys(this.clips)) {
            result.push(this.clips[key]);
        }
        return result;
    }

    clipsInIdOrder() {
        const result = this.allClips();
        result.sort((left, right) => compareIds(left.id, right.id));
        return result;
    }

    liveDurations() {
        const values = [];
        for (const clip of this.allClips()) {
            values.push(clip.end - clip.start);
        }
        return values;
    }

    historySize() {
        return this.history.length;
    }
}

module.exports = { Store, compareIds };
