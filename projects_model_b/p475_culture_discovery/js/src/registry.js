"use strict";
const { cloneItem } = require("./domain");

function compareIds(left, right) {
    if (left < right) {
        return -1;
    }
    if (left > right) {
        return 1;
    }
    return 0;
}

function createRegistry() {
    const items = new Map();
    const regions = new Map();
    const media = new Map();

    function link(item) {
        if (!regions.has(item.region)) {
            regions.set(item.region, new Set());
        }
        if (!media.has(item.medium)) {
            media.set(item.medium, new Set());
        }
        regions.get(item.region).add(item.ident);
        media.get(item.medium).add(item.ident);
    }

    function unlink(item) {
        for (const [index, key] of [[regions, item.region], [media, item.medium]]) {
            const bucket = index.get(key);
            if (bucket === undefined) {
                continue;
            }
            bucket.delete(item.ident);
            if (bucket.size === 0) {
                index.delete(key);
            }
        }
    }

    function add(item) {
        if (items.has(item.ident)) {
            return false;
        }
        items.set(item.ident, item);
        link(item);
        return true;
    }

    function get(ident) {
        return items.get(ident);
    }

    function replace(item) {
        const old = items.get(item.ident);
        if (old === undefined) {
            return false;
        }
        unlink(old);
        items.set(item.ident, item);
        link(item);
        return true;
    }

    function remove(ident) {
        const old = items.get(ident);
        if (old === undefined) {
            return false;
        }
        items.delete(ident);
        unlink(old);
        return true;
    }

    function allItems() {
        return Array.from(items.keys()).sort(compareIds).map((key) => items.get(key));
    }

    function candidates(region, medium) {
        let selected = null;
        if (region !== undefined) {
            selected = new Set(regions.get(region) || []);
        }
        if (medium !== undefined) {
            const mediumIds = media.get(medium) || new Set();
            if (selected === null) {
                selected = new Set(mediumIds);
            } else {
                selected = new Set(Array.from(selected).filter((ident) => mediumIds.has(ident)));
            }
        }
        if (selected === null) {
            return allItems();
        }
        return Array.from(selected).sort(compareIds).map((key) => items.get(key));
    }

    function snapshot() {
        const result = {};
        for (const key of Array.from(items.keys()).sort(compareIds)) {
            result[key] = cloneItem(items.get(key));
        }
        return result;
    }

    function restore(source) {
        items.clear();
        regions.clear();
        media.clear();
        for (const key of Object.keys(source).sort(compareIds)) {
            const item = cloneItem(source[key]);
            items.set(key, item);
            link(item);
        }
    }

    function count() {
        return items.size;
    }

    return { add, get, replace, remove, allItems, candidates, snapshot, restore, count };
}

module.exports = { createRegistry, compareIds };
