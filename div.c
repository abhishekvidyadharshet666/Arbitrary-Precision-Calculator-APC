#include "apc.h"

/* Long division by decimal digits. Result is the integer quotient. */
void division(node *head1, node *head2, node **headR, node **tailR)
{
    node *rh = NULL, *rt = NULL, *p;
    int q, cmp;
    for (p = head1; p; p = p->next) {
        insert_last(&rh, &rt, p->data);
        remove_pre_zeros(&rh);
        q = 0;
        while ((cmp = compare_list(rh, head2)) != OPERAND2) {
            /* Use a small decimal-array subtraction for rh - head2. */
            {
                int n = list_len(rh), m = list_len(head2), i, borrow = 0;
                int *x = calloc(n, sizeof(int)), *y = calloc(m, sizeof(int));
                node *t = rh; for (i = 0; i < n; i++, t = t->next) x[i] = t->data;
                t = head2; for (i = 0; i < m; i++, t = t->next) y[i] = t->data;
                for (i = 0; i < n; i++) {
                    int d2 = x[n - 1 - i] - borrow - (i < m ? y[m - 1 - i] : 0);
                    if (d2 < 0) { d2 += 10; borrow = 1; } else borrow = 0;
                    x[n - 1 - i] = d2;
                }
                delete_list(&rh, &rt);
                for (i = 0; i < n; i++) insert_last(&rh, &rt, x[i]);
                remove_pre_zeros(&rh);
                free(x); free(y);
            }
            q++;
        }
        insert_last(headR, tailR, q);
    }
    remove_pre_zeros(headR);
    delete_list(&rh, &rt);
}
