
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>
#include <ctype.h>

#define MAX_TOKENS 1000

typedef enum
{
    // keywords
    INT,
    PRINT,
    RETURN,

    // Id & numbers
    ID,
    NUMBER,

    // operators
    ASSIGN,
    ADD,
    SUB,
    MULTI,
    DIV,

    // parentheses
    LPAREN,
    RPAREN,

    // braces
    LBRACE,
    RBRACE,

    // comma and semicolen
    COMMA,
    SEMICOLEN,

    // end of file
    ENDOFFILE,

} TokenType;

typedef struct
{
    TokenType Tokentype;
    char lexeme[50]; // A set of characters in source file
    int lineNumber;
} token;

token tokens[MAX_TOKENS];
int tokenCount = 0;

void addToken(TokenType type, const char *lexeme, int line)
{

    if (tokenCount >= MAX_TOKENS)
    {
        fprintf(stderr, "Token array is full\n");
        exit(EXIT_FAILURE);
    }

    // Store token information
    tokens[tokenCount].Tokentype = type;

    if (strlen(lexeme) >= sizeof(tokens[tokenCount].lexeme))
    {
        fprintf(stderr, "Lexeme is too long at line %d\n", line);
        exit(EXIT_FAILURE);
    }

    strcpy(tokens[tokenCount].lexeme, lexeme);
    tokens[tokenCount].lineNumber = line;

    tokenCount++;
}

void tokenize(FILE *sourceFile)
{
    int ch;
    int line = 1;
    char Characterbuffer[100];

    while ((ch = fgetc(sourceFile)) != EOF)
    {

        if (ch == '\n')
        {
            line++;
        }

        if (isspace(ch))
        {
            continue;
        }

        if (isalpha(ch) || ch == '_')
        {
            int index = 0;
            while (isalnum(ch) || ch == '_')
            {

                if (index >= sizeof(Characterbuffer) - 1)
                {
                    fprintf(stderr, "Word is too long\n");
                    exit(EXIT_FAILURE);
                }

                Characterbuffer[index] = ch;
                index++;
                ch = fgetc(sourceFile);
            }

            Characterbuffer[index] = '\0';

            if (ch != EOF)
            {
                ungetc(ch, sourceFile);
            }

            if (strcmp(Characterbuffer, "int") == 0)
            {
                addToken(INT, Characterbuffer, line);
            }
            else if (strcmp(Characterbuffer, "return") == 0)
            {

                addToken(RETURN, Characterbuffer, line);
            }
            else if (strcmp(Characterbuffer, "print") == 0)
            {

                addToken(PRINT, Characterbuffer, line);
            }
            else
            {
                addToken(ID, Characterbuffer, line);
            }
        }

        else if (isdigit(ch))
        {
            int index = 0;
            while (isdigit(ch))
            {

                if (index >= sizeof(Characterbuffer) - 1)
                {
                    fprintf(stderr, "Word is too long\n");
                    exit(EXIT_FAILURE);
                }

                Characterbuffer[index] = ch;
                index++;
                ch = fgetc(sourceFile);
            }

            Characterbuffer[index] = '\0';

            if (ch != EOF)
            {
                ungetc(ch, sourceFile);
            }

            addToken(NUMBER, Characterbuffer, line);
        }
        else
        {
            char symbol[2] = {(char)ch, '\0'};

            switch (ch)
            {
                case '=':
                    addToken(ASSIGN, symbol, line);
                    break;

                case '+':
                    addToken(ADD, symbol, line);
                    break;

                case '-':
                    addToken(SUB, symbol, line);
                    break;

                case '*':
                    addToken(MULTI, symbol, line);
                    break;

                case '/':
                    addToken(DIV, symbol, line);
                    break;

                case '(':
                    addToken(LPAREN, symbol, line);
                    break;

                case ')':
                    addToken(RPAREN, symbol, line);
                    break;

                case '{':
                    addToken(LBRACE, symbol, line);
                    break;

                case '}':
                    addToken(RBRACE, symbol, line);
                    break;

                case ',':
                    addToken(COMMA, symbol, line);
                    break;

                case ';':
                    addToken(SEMICOLEN, symbol, line);
                    break;

                default:
                    fprintf(stderr, "Unexpected symbol '%c' at line %d\n", ch, line);
                    exit(EXIT_FAILURE);
            }
        }
    }
    
    if (!ferror(sourceFile)) {
    addToken(ENDOFFILE, "", line);
}
}

int main(int argc, char *argv[])
{

    if ((argc) != 2)
    {
        fprintf(stderr, "Usage: %s <source-file>\n", argv[0]);
        return EXIT_FAILURE;
    }

    FILE *sourceFile = fopen(argv[1], "r");
    if (sourceFile == NULL)
    {
        perror("Error opening file");
        exit(EXIT_FAILURE);
    }

    tokenize(sourceFile);

    if (ferror(sourceFile))
    {
        fprintf(stderr, "Error reading file\n");
        fclose(sourceFile);
        return EXIT_FAILURE;
    }

    fclose(sourceFile);

    for (int i = 0; i < tokenCount; i++)
    {
        printf("Token %d: type=%d, lexeme=%s, line=%d\n",
               i, tokens[i].Tokentype, tokens[i].lexeme, tokens[i].lineNumber);
    }

    return 0;
}
