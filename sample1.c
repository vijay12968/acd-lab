// Sample program to test the lexical analyzer
#include <stdio.h>
#include <string.h>

/* Multi-line comment:
   This demonstrates tokens */

int main()
{
    int age = 25;
    float salary = 50000.50;
    char name[] = "John Doe";
    char grade = 'A';
    
    if (age >= 18)
    {
        printf("Valid\n");
    }
    else
    {
        printf("Invalid\n");
    }
    
    for (int i = 0; i < 5; i++)
    {
        printf("%d\n", i);
    }
    
    return 0;
}
