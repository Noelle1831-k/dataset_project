# Data Classifier — Model-B CLI Contract

A deterministic, integer-only centroid classifier. Input is a line protocol on stdin; every result goes to stdout. Blank lines are ignored. Every command exits 0, including malformed input, which emits exactly `ERR <CODE>`.

## State

Each sample has a unique identifier, a class label, and integer coordinates `x y` in `[-100000, 100000]`. Mutations invalidate the current model. `TRAIN` builds one centroid per class using truncation-toward-zero integer averages. A prediction selects the nearest centroid by squared Euclidean distance; ties break by class label ascending. `LEADERBOARD` ranks trained classes by count descending then label ascending and reports spread (sum of squared distances to the class centroid).

## Commands

- `REGISTER <id> <class> <x> <y>` — create a sample. Duplicate id: `ERR EXISTS`.
- `UPDATE <id> <class> <x> <y>` — replace attributes. Missing id: `ERR NOT_FOUND`.
- `REMOVE <id>` — delete a sample. Missing id: `ERR NOT_FOUND`.
- `TRAIN` — rebuild centroids and report class count, sample count, and resubstitution accuracy in basis points.
- `PREDICT <x> <y>` — nearest-centroid prediction. No trained model: `ERR NO_MODEL`.
- `LEADERBOARD [k] [min_count]` — top `k` classes (default 5, range 1..10) with at least `min_count` members (default 0, range 0..10000).
- `ROLLBACK [steps]` — restore up to `steps` snapshots (default 1, range 1..20); reports actual restorations.
- `EXIT` or `QUIT` — terminate successfully. EOF also terminates successfully.

Identifiers use 1..16 characters from `[A-Za-z0-9_]`. Class labels use 1..16 characters beginning with a letter, then letters, digits, or underscore; labels are case-sensitive. Integers must be plain base-10 tokens (optional leading sign, no whitespace).

## Error codes

`ERR ARGS` wrong arity, `ERR SYNTAX` invalid identifier/label, `ERR TYPE` non-integer, `ERR RANGE` numeric bound failure, `ERR EXISTS` duplicate id, `ERR NOT_FOUND` absent id, `ERR NO_DATA` training an empty repository, `ERR NO_MODEL` prediction/ranking before training, `ERR NO_HISTORY` empty rollback journal, `ERR UNKNOWN` unrecognized command. Parsing stops at the first invalid argument.

## Output shapes

```text
REGISTER id=<id> class=<class> total=<n>
UPDATE id=<id> class=<class> total=<n>
REMOVE id=<id> total=<n>
TRAIN classes=<n> samples=<n> accuracy_bps=<n>
PREDICT class=<label> distance=<n> centroids=<n>
LEADERBOARD rank=<r> class=<label> count=<n> centroid=<x>,<y> spread=<n>
ROLLBACK restored=<n> total=<n> trained=<0|1>
```

Accuracy uses `correct * 10000 / sample_count` with floor division. Centroids and distances are exact signed 64-bit integers. Snapshot journal records only successful pre-mutation states; rollback restores the most recent snapshots first.
