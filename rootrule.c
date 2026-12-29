#include <stdio.h>
#include <stdbool.h>
#include <windows.h>

/* Каждое право занимает свой бит */
#define CAN_READ   (1 << 0)  /* 001 = 1 */
#define CAN_WRITE  (1 << 1)  /* 010 = 2 */
#define CAN_DELETE (1 << 2)  /* 100 = 4 */

/* user     - права, которые есть у пользователя
 * required - права, нужные для действия (может быть несколько битов)
 * Вернуть true, если доступ разрешён.
 */
bool has_access(unsigned char user, unsigned char required) {
    printf("%d & %d = %d", user , required, user & required);
    // if ((~user & required)) { // 100 & 110 = 100 011 Мой вариант
    //     return false;
    // } else {
    //     return true;
    //     break;
    // }
    if ((user & required) == required) { // 011 110 = 010 == 110, 011 010 = 010 == 010, 011 001 = 001 == 001 ИИ вариант
        return true;
    }
    return false;
}

unsigned char remove_access(unsigned char user, unsigned char right) {
    return user & ~right; // 011 101 = 010
}

void print_bits(unsigned char value) {
    int bit[8];
    for (int i = 0; i < 8; i++) {
        bit[i] = (value >> i) & 1;
        printf("%d", bit[i]);
    }
    for (int i = 8; i > 0; i--) {
        printf("%d", bit[i]);
    }
    printf("\n");
}

unsigned char set_bit(unsigned char value, int n)
{
    return value | (1 << n); // багодоря подказек 1 << n я понля что 1 перемецается как буто это индекс указал вместо и исходя я понял то | подойдет иделаьно чтобы склеить 
}

unsigned char toggle_bit(unsigned char value, int n)
{
    // int res = value | 1 << n;
    // if (res == value){
    //     res = value & ~(1 << n);
    // }// я уверен можно полегче это сделть но я сделал что попало в голову
    // return res; // багодоря подказек 1 << n я понля что 1 перемецается как буто это индекс указал вместо и исходя я понял то | подойдет иделаьно чтобы склеить 
    return value ^ (1 << n); // 0011 0010 ^ 0000 0010
}

int get_bit(unsigned char value, int n)
{
    return (value >> n);// 0101 << 2 = 0001 & 1 я седлал наоборот >> и тперь 1 но чесно говоря если бы я все понял я изнаяльно сделал бы >> 
}

int main(void)
{
    SetConsoleOutputCP(65001);
    SetConsoleCP(65001);
    unsigned char user = CAN_READ | CAN_WRITE; // 001 | 010 у него нет прав так как не одни 1 не совпали 000 Ой наоборот он може 011

    // printf("читать:           %d\n", has_access(user, CAN_READ));
    // printf("удалять:          %d\n", has_access(user, CAN_DELETE));
    // printf("писать и удалять: %d\n", has_access(user, CAN_WRITE | CAN_DELETE));
    // printf("писать: %d\n", has_access(user, CAN_WRITE));

    // printf("Забрать читать:           %d\n", remove_access(user, CAN_READ));
    // printf("Забрать писать:           %d\n", remove_access(user, CAN_WRITE));
    // printf("Забрать удалять:          %d\n", remove_access(user, CAN_DELETE));
    // print_bits(15);

    // printf("%d\n",set_bit(5, 1)); // 7 тоесть в 0101 должно в 1 индекс быть 1
    printf("%d\n",toggle_bit(50, 1)); 
    // printf("%d\n",get_bit(5, 128)); // 1 тоесть в 0[1]01 надо 2 индекс 
    return 0;
}