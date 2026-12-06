# MealBox — headless line-protocol meal-kit planner

MealBox manages a partner-restaurant dish catalog and weekly meal-kit boxes.
Every line on stdin is one command; blank lines are ignored; `QUIT` or EOF
terminates with exit code `0`. Invalid input prints `ERR <CODE>` on stdout and
the session continues (exit code stays `0`).

## Data model

- Dish: `id` 1..999999, `restaurant` 1..24 chars (alnum, `_`, `-`),
  `prep` minutes 0..1440, `price` cents 1..500000, `cals` 0..5000.
- Box: `id` 1..999999, `user` 1..24 chars, `day` 0..6, `picks` at most 4 dish
  ids, `status` in OPEN / CONFIRMED / CANCELLED.

## Commands

| Command | Reply |
|---|---|
| `DISH id restaurant prep price cals` | `OK DISH id` |
| `BOX id user day` | `OK BOX id` |
| `PICK boxId dishId` | `OK PICK boxId dishId n` |
| `DROP boxId dishId` | `OK DROP boxId dishId n` |
| `CONFIRM boxId` | `OK CONFIRM boxId subtotal=S discount=D total=T prep=P slot=K` |
| `CANCEL boxId` | `OK CANCEL boxId` |
| `UNDO` | `OK UNDO KIND` |
| `LIST status` | rows `boxId user day status n total`, or `EMPTY` |
| `RANK k` | rows `pos boxId total`, or `EMPTY` |
| `STATS` | 3 summary lines (`STATS ...`, `STATS ...`, `SLOTS ...`) |

## Pricing and scheduling rules

- Discount basis points by pick count: 2 picks -> 500 bp, 3 -> 800 bp,
  4 -> 1000 bp. `discount = subtotal * bp / 10000` (floor of non-negative
  integers), `total = subtotal - discount`.
- Packing time `eff = prepTotal + 15 * picks`, delivery slot
  `slot = (eff + 119) / 120` (integer floor, minimum 1); slots above 6 are
  rejected with `ERR SLOT`.
- `RANK` orders confirmed boxes by `total` descending, then `slot` ascending,
  then `id` ascending.
- `STATS` reports box counts, catalog size, confirmed revenue, integer average
  ticket (`revenue / confirmed`), most-picked dish (ties -> smaller id) and
  the slot load histogram for slots 1..6.

## Error codes

`ERR ARGS`, `ERR RANGE`, `ERR DUP_DISH`, `ERR DUP_BOX`, `ERR NOBOX`,
`ERR NODISH`, `ERR BOX_STATE`, `ERR DUP_PICK`, `ERR CAP`, `ERR NO_PICK`,
`ERR TOOFEW`, `ERR SLOT`, `ERR NOUNDO`, `ERR CMD`.
