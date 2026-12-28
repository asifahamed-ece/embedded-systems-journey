#include <inttypes.h>
#include <stdio.h>

unsigned count_ones(uint32_t x)
{
    unsigned count = 0;
    
    while(x != 0){
        x &= (x-1);
        count++;
    }
    return count;
}

int main(void)
{
    uint32_t x;
    printf("Enter a Positive Integer: ");
    if (scanf("%" SCNi32, (int32_t *) &x) != 1){
        return 1;
    } 
    printf("HIGH bit count : %u\n", count_ones(x));
}
