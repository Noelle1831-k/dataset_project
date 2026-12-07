#include "common.h"

int main(void) {
    Registry registry;
    Journal journal;
    memset(&registry, 0, sizeof(registry));
    memset(&journal, 0, sizeof(journal));
    char raw[512];
    while (fgets(raw, sizeof(raw), stdin) != NULL) {
        Decoded decoded = lex_decode(raw);
        if (decoded.blank) continue;
        if (decoded.error[0] != '\0') {
            printf("ERR %s\n", decoded.error);
            continue;
        }
        if (strcmp(decoded.command, "EXIT") == 0 ||
            strcmp(decoded.command, "QUIT") == 0) {
            if (decoded.fields.count != 0) {
                printf("ERR ARG\n");
                continue;
            }
            return 0;
        }
        char lines[MAX_LINES][OUT_LINE_MAX];
        int count = ops_execute(decoded.command, &decoded.fields, &registry,
                                &journal, lines, MAX_LINES);
        for (int i = 0; i < count; i++) printf("%s\n", lines[i]);
    }
    return 0;
}
