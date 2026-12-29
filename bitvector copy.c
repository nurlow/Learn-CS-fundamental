#include <stdio.h>
#include <string.h>

int main (void) 
{
    int numbers[] = {3, 7, 15, 3, 100, 7, 42, 1, 100};
    size_t length = sizeof(numbers) / sizeof(numbers[0]);
    size_t arr_size = (length + 7) / 8;
    unsigned char arr[arr_size]; // должно получится 0001 0100 тоесть совподет с дубликатоми в идексе в массиве numbers[] 
    memset(arr, 0, arr_size);
    for (int i = 0; i< length; i++)
    {
        printf("[%d]: %d",i, numbers[i]);
        for (int j=0; j<i; j++)
        {
            if (numbers[j] == numbers[i])
            {
                arr[i / 8] = arr[i / 8] | (1 << (7 - (i % 8)));
                break;
            }
        }
        printf(", %d", arr[i / 8]);
        printf("\n");
    }
    return 0;
}