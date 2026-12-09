#include "apc.h"

int insert_first(node **head, node **tail, int data)
{
    node *newnode = malloc(sizeof(node));
    if (!newnode) return FAILURE;
    newnode->data = data; newnode->prev = NULL; newnode->next = *head;
    if (*head) (*head)->prev = newnode; else *tail = newnode;
    *head = newnode;
    return SUCCESS;
}

int insert_last(node **head, node **tail, int data)
{
    node *newnode = malloc(sizeof(node));
    if (!newnode) return FAILURE;
    newnode->data = data; newnode->next = NULL; newnode->prev = *tail;
    if (*tail) (*tail)->next = newnode; else *head = newnode;
    *tail = newnode;
    return SUCCESS;
}

int delete_list(node **head, node **tail)
{
    node *temp = *head;
    while (temp) { node *next = temp->next; free(temp); temp = next; }
    *head = *tail = NULL;
    return SUCCESS;
}

void create_list(char *opr, node **head, node **tail)
{
    int i;
    for (i = 0; opr[i]; i++)
        if (opr[i] >= '0' && opr[i] <= '9') insert_last(head, tail, opr[i] - '0');
}

void print_list(node *head)
{
    if (!head) { printf("0"); return; }
    while (head) { printf("%d", head->data); head = head->next; }
    printf("\n");
}

int compare_list(node *head1, node *head2)
{
    int len1 = list_len(head1), len2 = list_len(head2);
    if (len1 > len2) return OPERAND1;
    if (len1 < len2) return OPERAND2;
    while (head1 && head2) {
        if (head1->data > head2->data) return OPERAND1;
        if (head1->data < head2->data) return OPERAND2;
        head1 = head1->next; head2 = head2->next;
    }
    return SAME;
}

int list_len(node *head)
{
    int n = 0;
    while (head) { n++; head = head->next; }
    return n;
}

void remove_pre_zeros(node **head)
{
    while (*head && (*head)->data == 0 && (*head)->next) {
        node *temp = *head; *head = temp->next; (*head)->prev = NULL; free(temp);
    }
}

int cla_validation(int argc, char *argv[])
{
    int i, j;
    if (argc != 4) { printf("Usage: ./apc operand1 operator operand2\n"); return FAILURE; }
    if (strlen(argv[2]) != 1 || !strchr("+-xX/", argv[2][0])) { printf("Invalid operator\n"); return FAILURE; }
    for (i = 1; i <= 3; i += 2) {
        if (argv[i][0] == '\0' || ((argv[i][0] == '-' || argv[i][0] == '+') && argv[i][1] == '\0')) {
            printf("Invalid operand\n"); return FAILURE;
        }
        for (j = (argv[i][0] == '-' || argv[i][0] == '+') ? 1 : 0; argv[i][j]; j++) {
            if (argv[i][j] < '0' || argv[i][j] > '9') { printf("Invalid operand\n"); return FAILURE; }
        }
    }
    if (argv[2][0] == '/' && strspn(argv[3] + (argv[3][0] == '-' || argv[3][0] == '+'), "0") == strlen(argv[3] + (argv[3][0] == '-' || argv[3][0] == '+'))) {
        printf("Division by zero\n"); return FAILURE;
    }
    return SUCCESS;
}
