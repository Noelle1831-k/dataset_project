#include "app.h"

const char *undo_kind_name(UndoKind kind) {
    switch (kind) {
        case UNDO_ADD:
            return "ADD";
        case UNDO_UPD:
            return "UPD";
        case UNDO_DEL:
            return "DEL";
        case UNDO_BUDGET:
            return "BUDGET";
        case UNDO_GOAL:
            return "GOAL";
        case UNDO_SAVE:
            return "SAVE";
        default:
            return "UNKNOWN";
    }
}

void apply_undo(State *state, const UndoRecord *record) {
    switch (record->kind) {
        case UNDO_ADD:
            state_drop_expense(state, record->id);
            break;
        case UNDO_UPD: {
            Expense *expense = state_find_expense_ptr(state, record->id);
            if (expense != NULL) {
                expense->amount = record->amount;
                expense->day = record->day;
            }
            break;
        }
        case UNDO_DEL:
            state_add_expense(state, &record->expense);
            break;
        case UNDO_BUDGET:
            if (record->has_prev) {
                state_set_budget(state, record->category, record->prev);
            } else {
                state_remove_budget(state, record->category);
            }
            break;
        case UNDO_GOAL:
            state_drop_goal(state, record->id);
            break;
        case UNDO_SAVE: {
            Goal *goal = state_find_goal_ptr(state, record->id);
            if (goal != NULL && goal->saved >= record->amount) {
                goal->saved -= record->amount;
            }
            break;
        }
        default:
            break;
    }
}
