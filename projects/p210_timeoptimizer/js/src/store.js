"use strict";

// Core task container with id-ordered iteration and snapshot support.

const MAX_TASKS = 512;

function makeTask(id, dur, prio, deadline, deps) {
    return { id: id, dur: dur, prio: prio, deadline: deadline, deps: deps };
}

function cloneTask(task) {
    return { id: task.id, dur: task.dur, prio: task.prio, deadline: task.deadline, deps: task.deps.slice() };
}

class Store {
    constructor() {
        this.tasks = new Map();
    }

    count() {
        return this.tasks.size;
    }

    has(id) {
        return this.tasks.has(id);
    }

    get(id) {
        return this.tasks.get(id);
    }

    insert(task) {
        if (this.tasks.has(task.id)) {
            return false;
        }
        if (this.tasks.size >= MAX_TASKS) {
            return false;
        }
        this.tasks.set(task.id, task);
        return true;
    }

    replace(task) {
        if (!this.tasks.has(task.id)) {
            return false;
        }
        this.tasks.set(task.id, task);
        return true;
    }

    remove(id) {
        if (!this.tasks.has(id)) {
            return false;
        }
        this.tasks.delete(id);
        for (const other of this.tasks.values()) {
            if (other.deps.indexOf(id) >= 0) {
                const trimmed = other.deps.filter((dep) => dep !== id);
                other.deps = trimmed;
            }
        }
        return true;
    }

    sortedIds() {
        const ids = [];
        for (const id of this.tasks.keys()) {
            ids.push(id);
        }
        ids.sort((a, b) => a - b);
        return ids;
    }

    snapshot() {
        const frame = new Store();
        for (const id of this.sortedIds()) {
            frame.tasks.set(id, cloneTask(this.tasks.get(id)));
        }
        return frame;
    }

    restore(frame) {
        this.tasks = new Map();
        for (const id of frame.sortedIds()) {
            const task = frame.tasks.get(id);
            this.tasks.set(id, cloneTask(task));
        }
    }
}

module.exports = { MAX_TASKS: MAX_TASKS, makeTask: makeTask, cloneTask: cloneTask, Store: Store };
