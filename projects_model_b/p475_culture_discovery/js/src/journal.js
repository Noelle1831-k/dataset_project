"use strict";
const { cloneItem } = require("./domain");

function createJournal(initial) {
    const snapshots = [];

    function cloneSnapshot(snapshot) {
        const stored = {};
        for (const key of Object.keys(snapshot).sort()) {
            const item = snapshot[key];
            if (item.ident !== key) {
                throw new TypeError("snapshot identity mismatch");
            }
            stored[key] = cloneItem(item);
        }
        return stored;
    }

    function record(snapshot) {
        snapshots.push(cloneSnapshot(snapshot));
        return snapshots.length - 1;
    }

    function current() {
        return snapshots.length - 1;
    }

    function contains(version) {
        return version >= 0 && version < snapshots.length;
    }

    function replay(version) {
        return cloneSnapshot(snapshots[version]);
    }

    record(initial);
    return { record, current, contains, replay };
}

module.exports = { createJournal };
