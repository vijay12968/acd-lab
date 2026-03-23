#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <conio.h>

#define MAX_BUFFER 20000
#define MAX_TOKEN 1000
#define KEYWORD_COUNT 32

int main()
{
    char *s = (char *)malloc(MAX_BUFFER);
    char *t = (char *)malloc(MAX_TOKEN);
    
    char *keywords[KEYWORD_COUNT] = {
        "auto", "break", "case", "char", "const", "continue", "default", "do",
        "double", "else", "enum", "extern", "float", "for", "goto", "if",
        "int", "long", "register", "return", "short", "signed", "sizeof",
        "static", "struct", "switch", "typedef", "union", "unsigned", "void",
        "volatile", "while"
    };
    
    int i, j, k, c;
    char filename[100];
    char ch;
    FILE *fp;
    
    printf("Enter filename: ");
    scanf("%s", filename);
    
    fp = fopen(filename, "r");
    if (fp == NULL)
    {
        printf("File cannot be opened\n");
        return 1;
    }
    
    // Read entire file into buffer
    k = 0;
    while ((ch = fgetc(fp)) != EOF && k < MAX_BUFFER - 1)
    {
        s[k] = ch;
        k++;
    }
    s[k] = '\0';
    fclose(fp);
    
    i = 0;
    while (s[i] != '\0')
    {
        j = 0;
        c = 0;
        
        // Preprocessor directive
        if (s[i] == '#')
        {
            printf("#");
            i++;
            while (s[i] != '\n' && s[i] != '\0')
            {
                printf("%c", s[i]);
                i++;
            }
            printf(" --> Preprocessor directive\n");
            if (s[i] == '\n') 
                i++;
        }
        
        // Identifiers and Keywords
        else if (isalpha(s[i]) || s[i] == '_')
        {
            while ((isalnum(s[i]) || s[i] == '_') && s[i] != '\0')
            {
                t[j] = s[i];
                i++;
                j++;
            }
            t[j] = '\0';
            
            // Check if keyword
            c = 0;
            for (k = 0; k < KEYWORD_COUNT; k++)
            {
                if (strcmp(t, keywords[k]) == 0)
                {
                    c = 1;
                    break;
                }
            }
            
            if (c == 1)
            {
                printf("%s --> Keyword\n", t);
            }
            else if (s[i] == '(')
            {
                printf("%s --> Function\n", t);
            }
            else
            {
                printf("%s --> Identifier\n", t);
            }
        }
        
        // String literals
        else if (s[i] == '"')
        {
            printf("\"");
            i++;
            while (s[i] != '"' && s[i] != '\0')
            {
                printf("%c", s[i]);
                i++;
            }
            if (s[i] == '"')
            {
                printf("\"");
                i++;
            }
            printf(" --> String literal\n");
        }
        
        // Character literals
        else if (s[i] == '\'')
        {
            printf("'");
            i++;
            while (s[i] != '\'' && s[i] != '\0')
            {
                printf("%c", s[i]);
                i++;
            }
            if (s[i] == '\'')
            {
                printf("'");
                i++;
            }
            printf(" --> Character literal\n");
        }
        
        // Comments - Single line
        else if (s[i] == '/' && s[i + 1] == '/')
        {
            printf("//");
            i += 2;
            while (s[i] != '\n' && s[i] != '\0')
            {
                printf("%c", s[i]);
                i++;
            }
            printf(" --> Single-line comment\n");
        }
        
        // Comments - Multi line
        else if (s[i] == '/' && s[i + 1] == '*')
        {
            printf("/*");
            i += 2;
            while (!(s[i] == '*' && s[i + 1] == '/') && s[i] != '\0')
            {
                printf("%c", s[i]);
                i++;
            }
            if (s[i] == '*' && s[i + 1] == '/')
            {
                printf("*/");
                i += 2;
            }
            printf(" --> Multi-line comment\n");
        }
        
        // Numbers (integers and floats)
        else if (isdigit(s[i]))
        {
            while ((isdigit(s[i]) || s[i] == '.') && s[i] != '\0')
            {
                printf("%c", s[i]);
                i++;
            }
            printf(" --> Number\n");
        }
        
        // Special symbols and brackets
        else if (s[i] == '[' || s[i] == ']' || s[i] == '(' || 
                 s[i] == ')' || s[i] == '{' || s[i] == '}')
        {
            printf("%c --> Special symbol\n", s[i]);
            i++;
        }
        
        // Operators
        else if (s[i] == '=' || s[i] == '+' || s[i] == '-' || 
                 s[i] == '*' || s[i] == '/' || s[i] == '%' || 
                 s[i] == '<' || s[i] == '>' || s[i] == '&' || 
                 s[i] == '|' || s[i] == '!' || s[i] == '^' || 
                 s[i] == '~')
        {
            printf("%c", s[i]);
            i++;
            
            // Check for multi-character operators
            if (s[i] == '=')
            {
                printf("%c", s[i]);
                i++;
            }
            else if ((s[i - 1] == '+' || s[i - 1] == '-') && s[i] == s[i - 1])
            {
                printf("%c", s[i]);
                i++;
            }
            printf(" --> Operator\n");
        }
        
        // Terminators
        else if (s[i] == ';')
        {
            printf("%c --> Statement terminator\n", s[i]);
            i++;
        }
        
        // Separators
        else if (s[i] == ',')
        {
            printf("%c --> Separator\n", s[i]);
            i++;
        }
        
        else if (s[i] == '.')
        {
            printf("%c --> Dot operator\n", s[i]);
            i++;
        }
        
        // Skip whitespace and newlines
        else if (isspace(s[i]))
        {
            i++;
        }
        
        else
        {
            i++;
        }
    }
    
    free(s);
    free(t);
    getch();
    
    return 0;
}
