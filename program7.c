#include <stdio.h>
#include <ctype.h>

#define MAX 100

char stack[MAX];
int top = -1;

void push(char c) {
    stack[++top] = c;
}

char pop() {
    if (top == -1) return '\0';
    return stack[top--];
}

char peek() {
    if (top == -1) return '\0';
    return stack[top];
}

int prec(char op) {
    if (op == '^') return 3;
    if (op == '*' || op == '/') return 2;
    if (op == '+' || op == '-') return 1;
    return 0;
}

int main() {
    char infix[MAX], postfix[MAX], ch;
    int i = 0, k = 0;

    printf("Enter infix expression: ");
    scanf("%s", infix);

    while ((ch = infix[i++]) != '\0') {
        if (isalnum((unsigned char)ch)) {
            postfix[k++] = ch;
        } else if (ch == '(') {
            push(ch);
        } else if (ch == ')') {
            while (top != -1 && peek() != '(')
                postfix[k++] = pop();
            if (peek() == '(') pop();
        } else {
            while (top != -1 && peek() != '(' &&
                   ((prec(peek()) > prec(ch)) ||
                    (prec(peek()) == prec(ch) && ch != '^'))) {
                postfix[k++] = pop();
            }
            push(ch);
        }
    }

    while (top != -1) {
        if (peek() != '(')
            postfix[k++] = pop();
        else
            pop();
    }

    postfix[k] = '\0';
    printf("Postfix expression: %s\n", postfix);
    return 0;
}