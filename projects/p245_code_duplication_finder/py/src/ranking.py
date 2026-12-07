"""LCS similarity engine and deterministic duplicate ranking."""

import store

NEAR_BP = 7000


def lcs_length(left, right):
    rows = len(left) + 1
    cols = len(right) + 1
    table = [[0] * cols for _ in range(rows)]
    for i in range(1, rows):
        for j in range(1, cols):
            if left[i - 1] == right[j - 1]:
                table[i][j] = table[i - 1][j - 1] + 1
            elif table[i - 1][j] >= table[i][j - 1]:
                table[i][j] = table[i - 1][j]
            else:
                table[i][j] = table[i][j - 1]
    return table[rows - 1][cols - 1]


def similarity(left, right):
    lcs = lcs_length(left, right)
    longest = max(len(left), len(right))
    score = (10000 * lcs) // longest
    return score, lcs, longest


def find_pairs(store_state, threshold, limit):
    blocks = store.blocks_by_id(store_state)
    pairs = []
    for i in range(len(blocks)):
        for j in range(i + 1, len(blocks)):
            score, lcs, longest = similarity(blocks[i]["tokens"], blocks[j]["tokens"])
            if score >= threshold:
                pairs.append((blocks[i]["id"], blocks[j]["id"], score, lcs, longest))
    pairs.sort(key=lambda row: (-row[2], row[0], row[1]))
    for block_a, block_b, score, lcs, longest in pairs[:limit]:
        print("PAIR {} {} {} {} {}".format(block_a, block_b, score, lcs, longest))
    print("END {}".format(len(pairs[:limit])))
