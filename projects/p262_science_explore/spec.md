# Science Explore CLI

Stateful virtual-lab experiment engine. Input is one command per line; blank lines are ignored.
EOF or `QUIT` exits with status 0. Invalid input prints an `ERR <CODE>` line and processing continues.

## Commands
- `ADD id PHYS|CHEM|BIO cost quality` create an experiment (`0<=cost<=100000`, `0<=quality<=100`).
- `SET id cost quality` update the budget and quality of an experiment.
- `DEL id` delete an experiment.
- `RUN id samples` simulate `1..1000` samples, print `RESULT id value`, and increment the run count.
- `UNDO` revert the most recent ADD/SET/DEL/RUN and print `UNDO <type> <id>`.
- `QUERY field|ALL min_quality max_cost` list matching experiments in ascending id order.
- `RANK field|ALL k` list the top `k` experiments by score (`quality*100-cost`) descending, cost ascending, id ascending.
- `STATS` print count, total runs, total quality, floored mean quality, and the leading experiment.

## Errors
`ERR CMD`, `ERR ARG`, `ERR FIELD`, `ERR RANGE`, `ERR EXISTS`, `ERR NOTFOUND`, `ERR EMPTY`.
