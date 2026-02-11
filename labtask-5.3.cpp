#include <stdio.h>
#include <ctype.h>
#include <string.h>

#define MAX 100

char stack[MAX];
int top = -1;

void push(char x) {
    stack[++top] = x;
}

char pop() {
    if (top == -1)
        return -1;
    return stack[top--];
}

int precedence(char op) {
    if (op == '^')
        return 3;
    if (op == '*' || op == '/')
        return 2;
    if (op == '+' || op == '-')
        return 1;
    return 0;
}

int main() {
    char infix[MAX], postfix[MAX];
    int i, j = 0;
    char symbol;

    printf("Enter Infix Expression: ");
    scanf("%s", infix);

    for (i = 0; i < strlen(infix); i++) {

        symbol = infix[i];

        if (isalnum(symbol)) {
            postfix[j++] = symbol;
        }

        else if (symbol == '(') {
            push(symbol);
        }

        else if (symbol == ')') {

            while (top != -1 && stack[top] != '(') {
                postfix[j++] = pop();
            }

            if (top == -1) {
                printf("Error: Mismatched Parentheses!\n");
                return 0;
            }

            pop();  
        }

        else {
            while (top != -1 && precedence(stack[top]) >= precedence(symbol)) {
                postfix[j++] = pop();
            }
            push(symbol);
        }
    }

    while (top != -1) {

        if (stack[top] == '(') {
            printf("Error: Mismatched Parentheses!\n");
            return 0;
        }

        postfix[j++] = pop();
    }

    postfix[j] = '\0';

    printf("Postfix Expression: %s\n", postfix);

    return 0;
}
