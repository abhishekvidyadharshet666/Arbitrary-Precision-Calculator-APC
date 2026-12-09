#include "apc.h"

int main(int argc, char *argv[])
{
    node *head1 = NULL, *tail1 = NULL, *head2 = NULL, *tail2 = NULL;
    node *headR = NULL, *tailR = NULL;
    int sign1, sign2, negative = 0, cmp;
    char oper;

    if (cla_validation(argc, argv) == FAILURE) return FAILURE;
    sign1 = argv[1][0] == '-';
    sign2 = argv[3][0] == '-';
    create_list(argv[1], &head1, &tail1);
    create_list(argv[3], &head2, &tail2);
    remove_pre_zeros(&head1);
    remove_pre_zeros(&head2);
    oper = argv[2][0];

    if (oper == '+') {
        if (sign1 == sign2) {
            addition(tail1, tail2, &headR, &tailR);
            negative = sign1;
        } else {
            cmp = compare_list(head1, head2);
            if (cmp == SAME) insert_last(&headR, &tailR, 0);
            else if (cmp == OPERAND1) { subtraction(tail1, tail2, &headR, &tailR); negative = sign1; }
            else { subtraction(tail2, tail1, &headR, &tailR); negative = sign2; }
        }
    } else if (oper == '-') {
        if (sign1 != sign2) {
            addition(tail1, tail2, &headR, &tailR);
            negative = sign1;
        } else {
            cmp = compare_list(head1, head2);
            if (cmp == SAME) insert_last(&headR, &tailR, 0);
            else if (cmp == OPERAND1) { subtraction(tail1, tail2, &headR, &tailR); negative = sign1; }
            else { subtraction(tail2, tail1, &headR, &tailR); negative = !sign1; }
        }
    } else if (oper == 'x' || oper == 'X') {
        multiplication(tail1, tail2, &headR, &tailR);
        negative = sign1 != sign2;
    } else if (oper == '/') {
        division(head1, head2, &headR, &tailR);
        negative = sign1 != sign2;
    }

    remove_pre_zeros(&headR);
    if (headR && headR->data == 0 && !headR->next) negative = 0;
    if (negative) printf("-");
    print_list(headR);

    delete_list(&head1, &tail1);
    delete_list(&head2, &tail2);
    delete_list(&headR, &tailR);
    return SUCCESS;
}
