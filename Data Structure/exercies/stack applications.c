/*
 * 06_stack_applications.c - IDE202 DSA evidence: applying a stack
 *   1. balanced bracket checker
 *   2. infix to postfix conversion (shunting-yard) for + - * / and ( )
 *   3. postfix evaluation
 * Operands are single digits to keep the tokenising simple. Inputs are limited to 63 characters.
 *
 * Compile: gcc -Wall -Wextra -std=c11 -g -fsanitize=address,undefined 06_stack_applications.c -o 06_stack_applications
 */
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include "test_util.h"

#define MAXLEN 64

/* O(n) time, O(n) space for the stack. Non-bracket characters are ignored. */
int balanced(const char *s) {
    char st[MAXLEN * 2];
    int top = 0;
    for (; *s; s++) {
        char c = *s;
        if (c == '(' || c == '[' || c == '{') {
            if (top == (int)sizeof st) return 0;
            st[top++] = c;
        } else if (c == ')' || c == ']' || c == '}') {
            if (top == 0) return 0;
            char open = st[--top];
            if (!((open == '(' && c == ')') || (open == '[' && c == ']') || (open == '{' && c == '}')))
                return 0;
        }
    }
    return top == 0;
}

static int prec(char op) {
    if (op == '+' || op == '-') return 1;
    if (op == '*' || op == '/') return 2;
    return 0;
}

/* O(n). Returns 0 on success and writes the postfix string to out (size MAXLEN);
 * returns -1 for unmatched parentheses, invalid characters or input that is too long. */
int infix_to_postfix(const char *in, char *out) {
    if (strlen(in) >= MAXLEN) return -1;
    char ops[MAXLEN];
    int top = 0, k = 0;
    for (; *in; in++) {
        char c = *in;
        if (c == ' ') continue;
        if (isdigit((unsigned char)c)) {
            out[k++] = c;
        } else if (c == '(') {
            ops[top++] = c;
        } else if (c == ')') {
            while (top > 0 && ops[top - 1] != '(') out[k++] = ops[--top];
            if (top == 0) return -1;            /* no matching '(' */
            top--;                               /* discard the '(' */
        } else if (prec(c) > 0) {
            /* pop operators of higher or equal precedence first (left-associative) */
            while (top > 0 && ops[top - 1] != '(' && prec(ops[top - 1]) >= prec(c))
                out[k++] = ops[--top];
            ops[top++] = c;
        } else {
            return -1;
        }
    }
    while (top > 0) {
        if (ops[top - 1] == '(') return -1;     /* no matching ')' */
        out[k++] = ops[--top];
    }
    out[k] = '\0';
    return 0;
}

/* O(n). Returns 0 and sets *result, or -1 on malformed input or division by zero. */
int eval_postfix(const char *pf, int *result) {
    int st[MAXLEN], top = 0;
    for (; *pf; pf++) {
        char c = *pf;
        if (isdigit((unsigned char)c)) {
            st[top++] = c - '0';
        } else {
            if (top < 2) return -1;              /* not enough operands */
            int b = st[--top], a = st[--top];
            switch (c) {
                case '+': st[top++] = a + b; break;
                case '-': st[top++] = a - b; break;
                case '*': st[top++] = a * b; break;
                case '/': if (b == 0) return -1; st[top++] = a / b; break;
                default: return -1;
            }
        }
    }
    if (top != 1) return -1;
    *result = st[0];
    return 0;
}

static int calc(const char *infix, char *postfix, int *value) {
    if (infix_to_postfix(infix, postfix) != 0) return -1;
    return eval_postfix(postfix, value);
}

static void test_brackets(void) {
    printf("\n== Balanced brackets ==\n");
    CHECK("\"()[]{}\" is balanced", balanced("()[]{}"));
    CHECK("\"{[()]}\" is balanced (nested)", balanced("{[()]}"));
    CHECK("empty string is balanced", balanced(""));
    CHECK("other characters are ignored: \"a(b[c]d)e\"", balanced("a(b[c]d)e"));
    CHECK("\"([)]\" is not balanced (wrong order)", !balanced("([)]"));
    CHECK("\"(((\" is not balanced (never closed)", !balanced("((("));
    CHECK("\")(\" is not balanced (closes before opening)", !balanced(")("));
    CHECK("\"{]\" is not balanced (mismatched type)", !balanced("{]"));
}

static void test_conversion(void) {
    printf("\n== Infix to postfix ==\n");
    char pf[MAXLEN];
    CHECK("3+4*2  ->  342*+", infix_to_postfix("3+4*2", pf) == 0 && strcmp(pf, "342*+") == 0);
    CHECK("(3+4)*2  ->  34+2*", infix_to_postfix("(3+4)*2", pf) == 0 && strcmp(pf, "34+2*") == 0);
    CHECK("8/2/2 is left-associative  ->  82/2/", infix_to_postfix("8/2/2", pf) == 0 && strcmp(pf, "82/2/") == 0);
    CHECK("spaces are ignored: \"1 + 2\"  ->  12+", infix_to_postfix("1 + 2", pf) == 0 && strcmp(pf, "12+") == 0);
    CHECK("unmatched '(' is rejected", infix_to_postfix("(3+4", pf) == -1);
    CHECK("unmatched ')' is rejected", infix_to_postfix("3+4)", pf) == -1);
    CHECK("invalid character is rejected", infix_to_postfix("3+a", pf) == -1);
}

static void test_evaluation(void) {
    printf("\n== Postfix evaluation ==\n");
    char pf[MAXLEN];
    int v = 0;
    CHECK("3+4*2 = 11", calc("3+4*2", pf, &v) == 0 && v == 11);
    CHECK("(3+4)*2 = 14", calc("(3+4)*2", pf, &v) == 0 && v == 14);
    CHECK("8/2/2 = 2", calc("8/2/2", pf, &v) == 0 && v == 2);
    CHECK("9-3-2 = 4 (left to right)", calc("9-3-2", pf, &v) == 0 && v == 4);
    CHECK("2*(3+(4-1))*2 = 24 (nested)", calc("2*(3+(4-1))*2", pf, &v) == 0 && v == 24);
    CHECK("division by zero is reported, not a crash", calc("8/(4-4)", pf, &v) == -1);
    CHECK("malformed expression 3+*4 is reported", calc("3+*4", pf, &v) == -1);
    printf("  (example: 3+4*2 converts to \"342*+\" and evaluates to 11)\n");
}

int main(void) {
    printf("IDE202 Stack Applications Evidence\n");
    test_brackets();
    test_conversion();
    test_evaluation();
    return test_summary();
}