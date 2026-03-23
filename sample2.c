#include <stdio.h>

// Single line comment
int add(int a, int b)
{
    return a + b;
}

int main()
{
    int x = 10;
    int y = 20;
    int result = 0;
    
    result = add(x, y);
    
    printf("Sum: %d\n", result);
    
    return 0;
}
