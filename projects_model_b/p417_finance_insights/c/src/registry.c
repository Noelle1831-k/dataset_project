#include "common.h"

static void bump(Account *account, int kind, int64_t amount, int sign) {
    if (kind == KIND_INCOME) account->income += sign * amount;
    else account->expense += sign * amount;
}

Txn *reg_txn(Registry *reg, const char *id) {
    for (int i = 0; i < reg->txn_slots; i++) {
        if (reg->txns[i].active && strcmp(reg->txns[i].txn_id, id) == 0) return &reg->txns[i];
    }
    return NULL;
}

Account *reg_account(Registry *reg, const char *id) {
    for (int i = 0; i < reg->slots; i++) {
        if (reg->accounts[i].active && strcmp(reg->accounts[i].account_id, id) == 0) {
            return &reg->accounts[i];
        }
    }
    return NULL;
}

bool reg_add_account(Registry *reg, const Account *account) {
    if (reg_account(reg, account->account_id) != NULL || reg->slots >= MAX_ACCOUNTS) return false;
    reg->accounts[reg->slots] = *account;
    reg->slots++;
    return true;
}

bool reg_drop_account(Registry *reg, const char *id) {
    Account *account = reg_account(reg, id);
    if (account == NULL) return false;
    account->active = false;
    return true;
}

bool reg_add_txn(Registry *reg, const Txn *txn) {
    Account *owner = reg_account(reg, txn->account_id);
    if (owner == NULL || reg_txn(reg, txn->txn_id) != NULL || reg->txn_slots >= MAX_TXNS) return false;
    reg->txns[reg->txn_slots] = *txn;
    reg->txns[reg->txn_slots].active = true;
    bump(owner, txn->kind, txn->amount, 1);
    reg->txn_slots++;
    return true;
}

bool reg_remove_txn(Registry *reg, const char *id, Txn *removed) {
    Txn *txn = reg_txn(reg, id);
    if (txn == NULL) return false;
    *removed = *txn;
    txn->active = false;
    Account *owner = reg_account(reg, txn->account_id);
    bump(owner, txn->kind, txn->amount, -1);
    return true;
}

bool reg_revise_txn(Registry *reg, const char *id, int64_t amount, const char *category) {
    Txn *txn = reg_txn(reg, id);
    if (txn == NULL) return false;
    Account *owner = reg_account(reg, txn->account_id);
    bump(owner, txn->kind, txn->amount, -1);
    txn->amount = amount;
    strcpy(txn->category, category);
    bump(owner, txn->kind, amount, 1);
    return true;
}

int reg_txns_for(Registry *reg, const char *account_id, Txn *out, int capacity) {
    int count = 0;
    for (int i = 0; i < reg->txn_slots && count < capacity; i++) {
        if (reg->txns[i].active && strcmp(reg->txns[i].account_id, account_id) == 0) {
            out[count++] = reg->txns[i];
        }
    }
    return count;
}

int reg_all_accounts(Registry *reg, Account *out, int capacity) {
    int count = 0;
    for (int i = 0; i < reg->slots && count < capacity; i++) {
        if (reg->accounts[i].active) out[count++] = reg->accounts[i];
    }
    return count;
}
