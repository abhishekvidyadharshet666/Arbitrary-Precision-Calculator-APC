#include "apc.h"

/* Computes absolute difference; the first operand must be >= the second. */
void subtraction(node *tail1, node *tail2, node **headR, node **tailR)
{
    int borrow = 0, d;
    while (tail1) {
        d = tail1->data - borrow - (tail2 ? tail2->data : 0);
        if (d < 0) { d += 10; borrow = 1; } else borrow = 0;
        insert_first(headR, tailR, d);
        tail1 = tail1->prev;
        if (tail2) tail2 = tail2->prev;
    }
    remove_pre_zeros(headR);
}
