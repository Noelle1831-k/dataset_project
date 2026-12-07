"use strict";

function createJournal() {
    const stacks = new Map();
    const historyLimit = 128;

    function record(experiment) {
        let stack = stacks.get(experiment.ident);
        if (stack === undefined) {
            stack = [];
            stacks.set(experiment.ident, stack);
        }
        if (stack.length >= historyLimit) return false;
        stack.push(Object.assign({}, experiment));
        return true;
    }

    function restore(ident) {
        const stack = stacks.get(ident);
        if (stack === undefined || stack.length === 0) return undefined;
        return stack.pop();
    }

    function depth(ident) {
        const stack = stacks.get(ident);
        return stack === undefined ? 0 : stack.length;
    }

    return { record, restore, depth, historyLimit };
}

module.exports = { createJournal };
