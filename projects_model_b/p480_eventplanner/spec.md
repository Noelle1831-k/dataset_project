# EventPlanner Model-B

Line-oriented deterministic event-planning CLI. Events have an id, type, guest count,
budget in cents, ISO date, venue, and preference tags. Vendors have an id, category,
base fee, rating out of 100, capacity and tags. Commands register/update/remove entities,
filter and rank vendors, report budget-aware recommendations, inspect state, and roll
back committed mutations via a journal. All arithmetic is integer cents and basis points.
Invalid input prints `ERR <CODE>` and never terminates the session; `EXIT`, `QUIT`, or EOF
ends with status 0.
