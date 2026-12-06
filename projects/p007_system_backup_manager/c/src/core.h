#ifndef CORE_H
#define CORE_H

#include "types.h"
#include <stdio.h>

void vault_init(Vault *v);
void vault_free(Vault *v);
Volume *vault_find(Vault *v, const char *vid);
Volume *vault_find_name(Vault *v, const char *name);
Vault *vault_create(void);
int engine_handle(Vault *v, const char *line, char *out, size_t cap);

#endif
