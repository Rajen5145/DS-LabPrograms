/*
 * Program 2: Convert a parenthesized infix expression to postfix
 * Operands: single letters or digits
 * Operators: + - * / % ^   (^ is right-associative)
 */
#include <stdio.h>
#include <ctype.h>
#include <string.h>

#define MAX 100

char stack[MAX];
int top = -1;

void push(char c)
{
    stack[++top] = c;
}

char pop(void)
{
    return stack[top--];
}

int isOperator(char c)
{
    return c == '+' || c == '-' || c == '*' || c == '/' || c == '%' || c == '^';
}

int precedence(char c)
{
    switch (c) {
    case '^':
        return 3;
    case '*':
    case '/':
    case '%':
        return 2;
    case '+':
    case '-':
        return 1;
    default:
        return 0;
    }
}

/* Returns 1 on success, 0 if the expression is invalid. */
int infixToPostfix(const char *infix, char *postfix)
{
    int i, j = 0;
    char c;

    top = -1;
    for (i = 0; infix[i] != '\0'; i++) {
        c = infix[i];

        if (isspace((unsigned char)c))
            continue;

        if (isalnum((unsigned char)c)) {
            postfix[j++] = c;
        } else if (c == '(') {
            push(c);
        } else if (c == ')') {
            while (top != -1 && stack[top] != '(')
                postfix[j++] = pop();
            if (top == -1)
                return 0; /* no matching '(' */
            pop();        /* discard '(' */
        } else if (isOperator(c)) {
            /* Pop operators of higher precedence, or equal precedence
               when the incoming operator is left-associative. */
            while (top != -1 && stack[top] != '(' &&
                   (precedence(stack[top]) > precedence(c) ||
                    (precedence(stack[top]) == precedence(c) && c != '^')))
                postfix[j++] = pop();
            push(c);
        } else {
            return 0; /* invalid character */
        }
    }

    while (top != -1) {
        if (stack[top] == '(')
            return 0; /* no matching ')' */
        postfix[j++] = pop();
    }
    postfix[j] = '\0';
    return 1;
}

int main(void)
{
    char infix[MAX], postfix[MAX];

    printf("Enter a parenthesized infix expression: ");
    if (fgets(infix, MAX, stdin) == NULL)
        return 0;
    infix[strcspn(infix, "\n")] = '\0';

    if (infixToPostfix(infix, postfix))
        printf("Postfix expression: %s\n", postfix);
    else
        printf("Invalid expression\n");

    return 0;
}
