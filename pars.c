#include <stdio.h>

int dublicates(int arr[], int length, int isbool[]){ // размер всегда передают вторым аргументом  подсказала AI 
    size_t size = 0;
    for (int i=0;i<length;i++){
        // printf("-----------%d-----------: \n", i);
        isbool[i] = 0;
        for (int j=0;j<i;j++){
            // printf("%d==%d=%d \n", arr[i], arr[j], arr[i] == arr[j]);
            // printf("%d==%d=%d\n", arr[i], arr[j], arr[i] == arr[j]);
            if (arr[i] == arr[j]){
                isbool[i] = 1;
                break; // надо чтобы переходило дальше i++ но оно не дает то что хочу оно просто пропускает те кто с 1, Забйдь я подсказала AI и сделал braek до этого делл conuite
            }
            // isbool[i] = arr[i] == arr[j];
            // printf("%d",isbool[i]);
        }
        // isbool[i] = 1;
        printf("%d=%d\n", arr[i], isbool[i]);
        size += sizeof(arr[i]);
    }
    printf("Size: %zu",size);
    return 0;
}

int main(void){
    // int number[8000];
    // int isbool[8000];
    // size_t numlength = sizeof(number)/sizeof(number[0]);
    // size_t isboollength = sizeof(isbool)/sizeof(isbool[0]);
    // for (int i=0;i<numlength;i++){
    //     number[i] = i;
    //     isbool[i] = 0;
    //     if (i % 10 == 0) {
    //         number[i] = i-1;
    //         isbool[i] = 0;
    //     }
    //     // printf("%d %d \n", number[i][0], number[i][1]);
    // }
    int number[7] = { 300, 13, 2, 13, 7, 300, 1 };
    int isbool[7];
    
    dublicates(number, 7, isbool);
    return 0;
}
