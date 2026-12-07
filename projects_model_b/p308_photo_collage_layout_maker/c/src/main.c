#include "common.h"

#define INPUT_LINE 8192

static void print_error(StatusCode status) {
    printf("ERR %s\n", lex_status_name(status));
}

int main(void) {
    char line[INPUT_LINE];
    char output[512];
    OperationEngine engine;
    ops_init(&engine);
    while (fgets(line, sizeof(line), stdin) != NULL) {
        Command command;
        StatusCode status = lex_parse_line(line, &command);
        if (status != ST_OK) {
            print_error(status);
            continue;
        }
        if (command.blank) {
            continue;
        }
        if (strcmp(command.name, "EXIT") == 0 || strcmp(command.name, "QUIT") == 0) {
            if (command.field_count > 0) {
                print_error(ST_SYNTAX);
                continue;
            }
            break;
        }
        if (strcmp(command.name, "CREATE") == 0 || strcmp(command.name, "PLACE") == 0 ||
            strcmp(command.name, "ADJUST") == 0 || strcmp(command.name, "STYLE") == 0 ||
            strcmp(command.name, "ROLLBACK") == 0) {
            status = ops_apply(&engine, &command, output, sizeof(output));
            if (status == ST_OK) {
                printf("%s\n", output);
            } else {
                print_error(status);
            }
            continue;
        }
        if (strcmp(command.name, "FILTER") == 0) {
            Photo *selected = NULL;
            size_t count = 0;
            status = srch_select(&engine.registry, &command, &selected, &count);
            if (status != ST_OK) {
                print_error(status);
                continue;
            }
            printf("OK FILTER matched=%zu\n", count);
            for (size_t index = 0; index < count; ++index) {
                srch_render(&selected[index], output, sizeof(output));
                printf("%s\n", output);
            }
            free(selected);
            continue;
        }
        if (strcmp(command.name, "REPORT") == 0) {
            const char *template_id = NULL;
            Template *layout = NULL;
            status = lex_require(&command, "template", NULL);
            if (status != ST_OK) {
                print_error(status);
                continue;
            }
            template_id = lex_get(&command, "template");
            layout = reg_get_template(&engine.registry, template_id);
            if (layout == NULL) {
                print_error(ST_NOT_FOUND);
                continue;
            }
            status = met_render_report(&engine.registry, layout, output, sizeof(output));
            if (status == ST_OK) {
                printf("%s\n", output);
            } else {
                print_error(status);
            }
            continue;
        }
        print_error(ST_SYNTAX);
    }
    ops_free(&engine);
    return 0;
}
