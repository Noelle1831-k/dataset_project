# Profit Margin Analyzer

Commands are read from stdin, one per line. Blank lines are ignored. EOF or QUIT exits 0.
All money is represented as non-negative integer cents. Margins use basis points (bp).

## Records
ADD id name revenue cost [category]  -> OK ADD id margin_bp
UPDATE id revenue cost              -> OK UPDATE id margin_bp
DELETE id                           -> OK DELETE id
UNDO                                -> OK UNDO op id

revenue must be >= 1; cost must be >= 0. id and name are non-empty tokens.
category defaults to general. Duplicate ids produce ERR DUP; absent ids produce
ERR NOTFOUND; malformed commands produce ERR ARGS or ERR CMD.

## Queries
LIST [category] -> OK LIST n followed by ITEM lines sorted by id.
Each item: ITEM id name revenue cost profit margin_bp category.

RANK k [category] -> OK RANK n followed by RANK lines, best first.
Ordering is margin_bp descending, profit descending, then id ascending.
At most k products are emitted; k must be positive.

REPORT [category] -> OK REPORT n total_revenue total_cost total_profit margin_bp
STATS avg_revenue=.. avg_cost=.. avg_profit=.. best=id|- worst=id|-
The aggregate margin is trunc((profit*10000)/revenue) toward zero. Averages are
truncated toward zero. Empty categories report zeros and '-' endpoints.

## Numbers
margin_bp = trunc((revenue - cost) * 10000 / revenue) toward zero.
This is exact integer arithmetic and is identical in all four languages.
