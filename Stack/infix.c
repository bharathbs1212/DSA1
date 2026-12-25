#include <stdio.h>
#include <ctype.h>

char stack[50];
int top = -1;

void push(char x)
{
    stack[++top] = x;
}

char pop()
{
    return stack[top--];
}

int priority(char x)
{
    if(x == '+' || x == '-') return 1;
    if(x == '*' || x == '/') return 2;
    return 0;
}

int main()
{
    char exp[50];
    int i;

    printf("Enter infix expression: ");
    scanf("%s", exp);

    for(i = 0; exp[i] != '\0'; i++)
    {
        if(isalnum(exp[i]))
            printf("%c", exp[i]);

        else if(exp[i] == '(')
            push(exp[i]);

        else if(exp[i] == ')')
        {
            while(top != -1 && stack[top] != '(')
                printf("%c", pop());
            if(top != -1) pop();
        }
        else
        {
            while(top != -1 && stack[top] != '(' &&
                  priority(stack[top]) >= priority(exp[i]))
                printf("%c", pop());

            push(exp[i]);
        }
    }

    while(top != -1)
        printf("%c", pop());

    return 0;
}