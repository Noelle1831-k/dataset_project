#include "app.h"

int main(void) {
    char line[1024];
    char words[MAX_WORDS][TOKEN_LEN];
    char command[TOKEN_LEN];
    char output[2048];
    char planet[16];
    Colony colony;
    History history;
    memset(&colony, 0, sizeof(colony));
    clear_history(&history);
    while (fgets(line, sizeof(line), stdin) != NULL) {
        int count = split_words(line, words, MAX_WORDS);
        if (count == 0) {
            continue;
        }
        uppercase_copy(words[0], command, TOKEN_LEN);
        int args = count - 1;
        if (strcmp(command, "QUIT") == 0) {
            if (require_args(args, 0)) {
                break;
            }
            printf("ERR ARG\n");
        } else if (strcmp(command, "INIT") == 0) {
            long long credits = 0;
            long long alloys = 0;
            if (!require_args(args, 3)) {
                printf("ERR ARG\n");
                continue;
            }
            if (!valid_planet(words[1], planet)) {
                printf("ERR PLANET\n");
                continue;
            }
            if (!parse_integer(words[2], 0, 100000000, &credits)
                || !parse_integer(words[3], 0, 100000000, &alloys)) {
                printf("ERR ARG\n");
                continue;
            }
            colony_init(&colony, planet, credits, alloys);
            clear_history(&history);
            printf("INIT %s turn=0 credits=%lld alloys=%lld energy=30 food=20 pop=4 cap=4\n",
                planet, credits, alloys);
        } else if (strcmp(command, "BUILD") == 0) {
            if (!require_args(args, 1)) {
                printf("ERR ARG\n");
                continue;
            }
            if (!colony.active) {
                printf("ERR NO_INIT\n");
                continue;
            }
            int kind = type_from_name(words[1]);
            if (kind < 0) {
                printf("ERR TYPE\n");
                continue;
            }
            build_structure(&colony, kind, &history, output, sizeof(output));
            printf("%s\n", output);
        } else if (strcmp(command, "UPGRADE") == 0) {
            long long id = 0;
            if (!require_args(args, 1)) {
                printf("ERR ARG\n");
                continue;
            }
            if (!colony.active) {
                printf("ERR NO_INIT\n");
                continue;
            }
            if (!parse_integer(words[1], 1, 100000000, &id)) {
                printf("ERR ARG\n");
                continue;
            }
            upgrade_structure(&colony, (int)id, &history, output, sizeof(output));
            printf("%s\n", output);
        } else if (strcmp(command, "DEMOLISH") == 0) {
            long long id = 0;
            if (!require_args(args, 1)) {
                printf("ERR ARG\n");
                continue;
            }
            if (!colony.active) {
                printf("ERR NO_INIT\n");
                continue;
            }
            if (!parse_integer(words[1], 1, 100000000, &id)) {
                printf("ERR ARG\n");
                continue;
            }
            demolish_structure(&colony, (int)id, &history, output, sizeof(output));
            printf("%s\n", output);
        } else if (strcmp(command, "STEP") == 0) {
            long long ticks = 0;
            if (!require_args(args, 1)) {
                printf("ERR ARG\n");
                continue;
            }
            if (!parse_integer(words[1], 1, 50, &ticks)) {
                printf("ERR TICKS\n");
                continue;
            }
            if (!colony.active) {
                printf("ERR NO_INIT\n");
                continue;
            }
            advance_colony(&colony, (int)ticks, &history, output, sizeof(output));
            printf("%s\n", output);
        } else if (strcmp(command, "UNDO") == 0) {
            Colony previous;
            if (!require_args(args, 0)) {
                printf("ERR ARG\n");
                continue;
            }
            if (!colony.active) {
                printf("ERR NO_INIT\n");
                continue;
            }
            if (!restore_snapshot(&history, &previous)) {
                printf("ERR NO_UNDO\n");
                continue;
            }
            colony = previous;
            format_undo(&colony, &history, output, sizeof(output));
            printf("%s\n", output);
        } else if (strcmp(command, "REPORT") == 0) {
            if (args > 1) {
                printf("ERR ARG\n");
                continue;
            }
            if (!colony.active) {
                printf("ERR NO_INIT\n");
                continue;
            }
            int kind = KIND_ALL;
            if (args == 1) {
                kind = type_from_name(words[1]);
                char upper[TOKEN_LEN];
                uppercase_copy(words[1], upper, TOKEN_LEN);
                if (kind < 0 && strcmp(upper, "ALL") != 0) {
                    printf("ERR TYPE\n");
                    continue;
                }
            }
            render_report(&colony, kind, output, sizeof(output));
            printf("%s\n", output);
        } else {
            printf("ERR CMD\n");
        }
    }
    return 0;
}
