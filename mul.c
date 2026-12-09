#include "apc.h"

void multiplication(node *tail1, node *tail2, node **headR, node **tailR)
{
    int n = 0, m = 0, i, j, carry, v;
    node *p;
    for (p = tail1; p; p = p->prev) n++;
    for (p = tail2; p; p = p->prev) m++;
    if (!n || !m) { insert_last(headR, tailR, 0); return; }
    int *a = calloc(n, sizeof(int)), *b = calloc(m, sizeof(int));
    int *r = calloc(n + m, sizeof(int));
    if (!a || !b || !r) { free(a); free(b); free(r); return; }
    p = tail1; for (i = 0; i < n; i++, p = p->prev) a[i] = p->data;
    p = tail2; for (i = 0; i < m; i++, p = p->prev) b[i] = p->data;
    for (i = 0; i < n; i++) {
        carry = 0;
        for (j = 0; j < m; j++) {
            v = r[i + j] + a[i] * b[j] + carry;
            r[i + j] = v % 10; carry = v / 10;
        }
        j = i + m;
        while (carry) { v = r[j] + carry; r[j] = v % 10; carry = v / 10; j++; }
    }
    i = n + m - 1; while (i > 0 && r[i] == 0) i--;
    for (; i >= 0; i--) insert_last(headR, tailR, r[i]);
    free(a); free(b); free(r);
}
