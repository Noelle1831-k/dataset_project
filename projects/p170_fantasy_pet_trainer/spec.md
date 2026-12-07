# Fantasy Pet Trainer Specification

A deterministic stdin/stdout simulation engine. Every command is one line; blank lines are
ignored and `QUIT` (or EOF) exits with status 0. Invalid input prints a stable `ERR CODE`
line and never mutates state. All arithmetic is integer arithmetic.

## State

A pet record contains: id, species (`dragon`, `unicorn`, `phoenix`), power/speed/wisdom
(1..100), fly/race/battle skills (initially 0), energy (initially 100), wins and losses
(initially 0). Scores are:

- Overall score: `2*(fly+race+battle) + 3*power + 2*speed + 2*wisdom + 8*wins - 4*losses`.
- Contest score for mode `fly`: `4*fly + 2*wisdom + speed + 3*wins - 2*losses + energy/10`.
- Contest score for mode `race`: `4*race + 2*speed + power + 3*wins - 2*losses + energy/10`.
- Contest score for mode `battle`: `4*battle + 2*power + wisdom + 3*wins - 2*losses + energy/10`.
- Division is floor division on non-negative energy.

## Commands

- `ADD id species power speed wisdom` creates a pet. `OK ADD id`.
- `TRAIN id skill amount` adds to a skill and spends `2*amount` energy. Skills are
  `fly`, `race`, `battle`; amount is 1..20. `OK TRAIN id skill value energy`.
- `CONTEST mode id1 id2` compares two distinct pets using the mode score. Higher score
  wins, and the lexicographically smaller id wins a tie. Each pays 8 energy; the winner
  gains one win and the loser one loss. `OK CONTEST mode winner score1 score2`.
- `TOURNAMENT species` ranks every pet of that species by overall score and deterministic
  id tie-break. Pets with less than 10 energy are not eligible. Each participant pays 10
  energy; the winner gains 3 wins and every other participant gains one loss.
  `OK TOURNAMENT species winner participants winner_score`.
- `QUERY species|all [min_score]` prints `COUNT n`, then for each matching pet in overall
  score descending / id ascending order:
  `PET id species power speed wisdom fly race battle energy wins losses score`.
- `STATS species|all` prints `STATS count total average median maximum top_id`; the average
  is `total // count` and the median is the lower-middle value (average of the two middle
  values for even counts, again integer division). Empty result uses top id `-`.
- `UNDO [steps]` restores state from `steps` mutations ago (default 1); no snapshot means
  `ERR NO_HISTORY` and state is unchanged.

## Errors

`ERR SYNTAX`, `ERR ID`, `ERR SPECIES`, `ERR RANGE`, `ERR DUPLICATE`, `ERR UNKNOWN_PET`,
`ERR SAME_PET`, `ERR SKILL`, `ERR ENERGY`, `ERR EMPTY`, `ERR NO_HISTORY`, `ERR ARG`.

Limits: id has 1..16 ASCII alphanumeric/underscore characters; stats 1..100; amount 1..20;
score filter -100000..100000; undo steps 1..100; at most 100 pets and 100 history snapshots.
