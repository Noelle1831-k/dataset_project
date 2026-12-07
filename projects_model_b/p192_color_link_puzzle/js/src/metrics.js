"use strict";

function computeMetrics(links) {
    const count = links.length;
    if (count === 0) {
        return {
            count: 0, mean: 0, median: 0, p90: 0,
            spread: 0, outliers: 0, best_id: "NONE", best_score: 0,
        };
    }
    const scores = links.map((link) => link.score);
    const total = scores.reduce((sum, value) => sum + value, 0);
    const mean = Math.floor(total / count);
    const ordered = scores.slice().sort((a, b) => a - b);
    const median = Math.floor((ordered[Math.floor((count - 1) / 2)] + ordered[Math.floor(count / 2)]) / 2);
    const p90 = ordered[Math.floor(((count - 1) * 90 + 99) / 100)];
    const variance = Math.floor(scores.reduce((sum, value) => sum + (value - mean) ** 2, 0) / count);
    const outliers = scores.filter((value) => value > mean && (value - mean) ** 2 > 4 * variance).length;
    let best = links[0];
    for (const link of links) {
        if (link.score > best.score || (link.score === best.score && link.size > best.size) ||
            (link.score === best.score && link.size === best.size && link.seq < best.seq)) {
            best = link;
        }
    }
    return {
        count, mean, median, p90, spread: variance, outliers,
        best_id: best.id, best_score: best.score,
    };
}

function renderEval(board, registry, stats) {
    const passed = board.score >= board.target ? 1 : 0;
    const empty = board.grid.flat().filter((value) => value === 0).length;
    return [
        `EVAL score=${board.score} target=${board.target} passed=${passed} ` +
        `remaining=${board.rows * board.cols - empty} empty=${empty} chains=${registry.count()} cleared=${board.cleared}`,
        `STATS count=${stats.count} mean=${stats.mean} median=${stats.median} p90=${stats.p90} ` +
        `spread=${stats.spread} outliers=${stats.outliers} best_id=${stats.best_id} best_score=${stats.best_score}`,
    ];
}

function renderState(board, registry) {
    const empty = board.grid.flat().filter((value) => value === 0).length;
    const prev = board.prevColor === 0 ? "NONE" : String(board.prevColor);
    const lines = [
        `STATE rows=${board.rows} cols=${board.cols} level=${board.level} colors=${board.colors} ` +
        `moves=${board.moves} score=${board.score} target=${board.target} combo=${board.combo} ` +
        `cleared=${board.cleared} chains=${registry.count()} empty=${empty} prev=${prev}`,
    ];
    for (let row = 0; row < board.rows; row += 1) {
        lines.push(`ROW r=${row + 1} cells=${board.grid[row].join(",")}`);
    }
    return lines;
}

module.exports = { computeMetrics, renderEval, renderState };
