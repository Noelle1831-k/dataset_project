# Shopping Planner — Line Protocol Specification

All amounts are integer cents. Every command is one line of whitespace separated
tokens. Blank lines are ignored. Errors print `ERR <CODE>` and never abort the
stream; the process always exits `0` (also on `QUIT` or EOF).

## State
- `ShoppingList`: id (1..1000000), name (1..24 word chars), capacity (1..1000).
- `Item`: id, list_id, name, category (1..16 word chars), qty (1..999),
  price cents (0..100000000), zone (0..999), priority (0..9), done flag.

## Commands
| Command | Response |
| --- | --- |
| `LIST_ADD <list> <name> <cap>` | `OK LIST <list> <cap>` |
| `ITEM_ADD <item> <list> <name> <cat> <qty> <price> <zone> <prio>` | `OK ITEM <item> <list>` |
| `ITEM_UPDATE <item> <qty> <price> <prio>` | `OK UPDATE <item> <qty> <price> <prio>` |
| `ITEM_REMOVE <item>` | `OK REMOVE <item>` |
| `CHECK <item>` | `OK CHECK <item>` (marks purchased) |
| `UNDO` | `OK UNDO <kind>` where kind is the reverted command name |
| `ROUTE <list>` | `ROUTE <list> <stops> <distance> <id...>` greedy nearest zone walk from zone 0 and back |
| `TOTAL <list>` | `TOTAL <list> <lines> <qty_sum> <subtotal> <discount> <payable>` |
| `TOP <list> <k>` | `TOP <count> <id>:<cost> ...` cost desc, priority desc, id asc |
| `STATS <list>` | `STATS <list> <total> <checked> <unchecked> <cats> <min> <median> <max> <avg>` |
| `FILTER <list> <cat>` | `FILTER <count> <id> ...` unchecked only, id asc; `*` matches every category |

## Rules
- `TOTAL` counts unchecked items. Discount per line: `qty >= 5` gives
  `(qty * price * 5) // 100`, payable = subtotal - discount.
- `ROUTE` visits unchecked items by greedy nearest-zone selection (ties:
  zone asc, priority desc, id asc) starting at zone 0; distance is the summed
  absolute zone delta plus the walk back to zone 0.
- `STATS` covers all items; median is the lower-middle value; avg is floored.
- Errors: `ERR ARG`, `ERR RANGE`, `ERR NAME`, `ERR LIST_EXISTS`, `ERR NO_LIST`,
  `ERR ITEM_EXISTS`, `ERR NO_ITEM`, `ERR CAPACITY`, `ERR ALREADY_DONE`,
  `ERR EMPTY_HISTORY`, `ERR UNKNOWN`.
