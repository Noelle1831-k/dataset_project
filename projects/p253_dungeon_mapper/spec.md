# Dungeon Mapper CLI Specification

The engine is a deterministic stdin -> stdout dungeon layout simulator.
Blank lines are ignored, every error prints one `ERR <CODE>` line, and the
process always exits with code 0. Commands are case-sensitive.

## State

A map has a positive width and height. Tiles occupy one unique coordinate.
Kinds are `room`, `corridor`, `trap`, and `treasure`; a tile value is an
integer in 0..999. IDs use lowercase letters/digits/underscore, start with a
letter, and have at most 12 characters. At most 64 tiles and 256 links exist.

## Commands

* `INIT <w> <h>` clears the map and history. Dimensions are 1..50.
* `TILE ADD <id> <kind> <x> <y> <value>` creates a tile.
* `TILE EDIT <id> <x> <y> <value>` moves/retunes an existing tile.
* `TILE DEL <id>` removes a tile and all incident links.
* `LINK <id1> <id2>` adds an undirected link between two distinct tiles.
* `UNDO` restores the map before the latest successful mutation.
* `SCORE` prints the current objective score.
* `TOP <k> [kind]` prints up to k tiles ordered by points, then ID.
* `STATS` prints count/value/kind/link/connectivity statistics.
* `QUIT` exits; EOF exits as well.

## Integer Rules

Tile points: room `8 + value`, corridor `5 + value/2` (floor),
`trap = -(6 + value)`, `treasure = 12 + value*2`.
Map score is the sum of tile points plus `3 * links` plus
`5 * size_of_largest_connected_component`. All arithmetic is integer.

## Errors

`ERR SYNTAX`, `ERR INT`, `ERR TYPE`, `ERR ID`, `ERR RANGE`, `ERR EXISTS`,
`ERR POS`, `ERR CAPACITY`, `ERR MISSING`, `ERR DUP`, `ERR NOINIT`,
`ERR EMPTY_HISTORY`, `ERR LIMIT`, `ERR UNKNOWN`.
