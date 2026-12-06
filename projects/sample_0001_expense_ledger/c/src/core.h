#ifndef CORE_H
#define CORE_H

#include "types.h"
#include <stdbool.h>

void ledger_init(LedgerEngine *eng);
void ledger_free(LedgerEngine *eng);
bool ledger_process_line(LedgerEngine *eng, char *line);

#endif
