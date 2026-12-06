# Data Classifier CLI Specification

## Protocol
Read whitespace-separated commands from stdin until EOF or `QUIT`. Blank lines are ignored. All numbers and IDs are ASCII. Invalid operations print one `ERR <CODE>` line and never terminate the process. Successful commands print the lines specified below.

## Identifiers and limits
- Dataset/sample IDs: 1..32 chars from `[A-Za-z0-9_-]`.
- Features per dataset: 1..8; classes: 2..8; feature values: -10000..10000.
- Samples per dataset: 256; datasets: 64.
- Training neighbour count `k`: 1..20 and `k <= sample_count`.

## Commands
- `CREATE <ds> <features> <classes>` -> `OK CREATE <ds> <features> <classes>`; duplicate -> `ERR EXISTS`.
- `SET <ds> <sample> <label> <f1>...<fF>` -> `OK ADD ...` for a new row, `OK UPDATE ...` for replacement. Label must be in `[0,classes)`.
- `DEL <ds> <sample>` -> `OK DEL <ds> <sample>`; missing row -> `ERR NOENT`.
- `TRAIN <ds> <k>` -> `OK TRAIN <ds> <k> <samples>` when at least two classes and two samples exist. Stores the lazy k-NN hyperparameter.
- `PREDICT <ds> <f1>...<fF>` -> `OK PREDICT <ds> <class> <confidence_bp> <mean_distance>`.
- `EVAL <ds>` -> `EVAL <ds> <correct> <total> <accuracy_bp>` followed by one `CLASS <class> <support> <correct> <precision_bp> <mean_distance>` per used class.
- `UNDO` -> `OK UNDO <CREATE|SET|DEL|TRAIN>`; empty stack -> `ERR NOHIST`.

## Exact k-NN semantics
Distance is squared Euclidean distance, computed with integers. Neighbours sort by `(distance asc, sample_id asc)`. A query uses `min(k, available)` nearest rows (PREDICT uses all rows; EVAL excludes the row being evaluated). Votes select the largest count; equal counts select the smallest class ID. `confidence_bp = floor(winner_votes*10000/neighbours)`. Reported distance is `floor(sum of winner distances/winner_votes)`.

`EVAL` is leave-one-out. Accuracy is `floor(correct*10000/total)`. Class metrics are ranked by `precision_bp desc, support desc, class_id asc`. A class's mean distance is `floor(sum of prediction distances/support)` for predictions whose true label is that class.

## Undo
Each successful CREATE/SET/DEL/TRAIN pushes an inverse action. SET restores the prior row or removes a new row; DEL restores the deleted row; TRAIN restores the prior k (0 if untrained); CREATE removes the dataset. `QUIT` and EOF exit with status 0.
