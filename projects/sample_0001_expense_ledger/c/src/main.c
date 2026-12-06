#include "core.h"

#include <stdio.h>

int main(void) {
    LedgerEngine eng;
    ledger_init(&eng);
    char buf[4096];
    while (fgets(buf, sizeof(buf), stdin) != NULL) {
        if (ledger_process_line(&eng, buf)) {
            break;
        }
    }
    ledger_free(&eng);
    return 0;
}
