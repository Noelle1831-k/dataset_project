function createRegistry() {
    const items = new Map();

    function add(node) {
        items.set(node.id, node);
    }

    function get(nodeId) {
        return items.get(nodeId);
    }

    function remove(nodeId) {
        return items.delete(nodeId);
    }

    function allNodes() {
        return Array.from(items.values()).sort((left, right) =>
            left.id < right.id ? -1 : left.id > right.id ? 1 : 0);
    }

    function snapshot() {
        const state = {};
        for (const [key, node] of items.entries()) {
            state[key] = { ...node };
        }
        return state;
    }

    function restore(state) {
        items.clear();
        for (const key of Object.keys(state)) {
            items.set(key, { ...state[key] });
        }
    }

    function count() {
        return items.size;
    }

    function activeCount() {
        let total = 0;
        for (const node of items.values()) {
            if (node.state !== "SUPPRESSED") {
                total += 1;
            }
        }
        return total;
    }

    return { add, get, remove, allNodes, snapshot, restore, count, activeCount };
}

module.exports = { createRegistry };
