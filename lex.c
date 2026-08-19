#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX 1000

/* Function to check whether a word is a keyword */
int isKeyword(char *word)
{
    char keywords[][10] = {
        "int", "float", "char", "double",
        "if", "else", "for", "while",
        "do", "return", "void", "main"
    };

    int n = sizeof(keywords) / sizeof(keywords[0]);

    for (int i = 0; i < n; i++)
    {
        if (strcmp(word, keywords[i]) == 0)
            return 1;
    }

    return 0;
}

int main()
{
    char input[MAX];

    int i = 0;
    int tokenCount = 0;

    /* Token category counters */
    int keywords = 0;
    int identifiers = 0;
    int operators = 0;
    int constants = 0;
    int stringLiterals = 0;
    int separators = 0;

    /* Read input from the user */
    printf("Enter a C statement:\n");
    fgets(input, MAX, stdin);

    while (input[i] != '\0')
    {
        /* Ignore whitespace */
        if (isspace(input[i]))
        {
            i++;
            continue;
        }

        /* String Literal */
        if (input[i] == '"')
        {
            printf("\"");

            i++;

            while (input[i] != '"' && input[i] != '\0')
            {
                printf("%c", input[i]);
                i++;
            }

            if (input[i] == '"')
            {
                printf("\"");
                i++;
            }

            printf(" -> String Literal\n");

            stringLiterals++;
            tokenCount++;
        }

        /* Identifier or Keyword */
        else if (isalpha(input[i]) || input[i] == '_')
        {
            char word[100];
            int j = 0;

            while (isalnum(input[i]) || input[i] == '_')
            {
                word[j++] = input[i++];
            }

            word[j] = '\0';

            if (isKeyword(word))
            {
                printf("%s -> Keyword\n", word);
                keywords++;
            }
            else
            {
                printf("%s -> Identifier\n", word);
                identifiers++;
            }

            tokenCount++;
        }

        /* Number / Constant */
        else if (isdigit(input[i]))
        {
            char number[100];
            int j = 0;

            while (isdigit(input[i]) || input[i] == '.')
            {
                number[j++] = input[i++];
            }

            number[j] = '\0';

            printf("%s -> Constant\n", number);

            constants++;
            tokenCount++;
        }

        /* Operators */
        else if (strchr("+-*/%=<>!", input[i]))
        {
            char op[3];

            op[0] = input[i];
            op[1] = '\0';

            /* Check two-character operators */
            if ((input[i] == '=' ||
                 input[i] == '<' ||
                 input[i] == '>' ||
                 input[i] == '!') &&
                input[i + 1] == '=')
            {
                op[1] = '=';
                op[2] = '\0';
                i++;
            }

            printf("%s -> Operator\n", op);

            operators++;
            tokenCount++;

            i++;
        }

        /* Separators */
        else if (strchr(";,(){}[]", input[i]))
        {
            printf("%c -> Separator\n", input[i]);

            separators++;
            tokenCount++;

            i++;
        }

        /* Unknown character */
        else
        {
            printf("%c -> Unknown\n", input[i]);
            i++;
        }
    }

    /* Token Count */
    printf("\n========== TOKEN COUNT ==========\n");

    printf("Keywords       : %d\n", keywords);
    printf("Identifiers    : %d\n", identifiers);
    printf("Operators      : %d\n", operators);
    printf("Constants      : %d\n", constants);
    printf("String Literals: %d\n", stringLiterals);
    printf("Separators     : %d\n", separators);

    printf("---------------------------------\n");

    printf("Total Tokens   : %d\n", tokenCount);

    printf("=================================\n");

    return 0;
}
