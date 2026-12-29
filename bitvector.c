/* БИТОВЫЙ ВЕКТОР: 100 флагов в массиве байтов.
 * Делайте шаги по порядку. После каждого запускайте программу.
 *
 * Шпаргалка (value - один байт, n - номер бита 0..7):
 *   прочитать    (value >> n) & 1
 *   включить     value | (1 << n)
 *   выключить    value & ~(1 << n)
 *   переключить  value ^ (1 << n)
 *
 * Идея: массив - это полки, в каждой полке (байте) 8 клеток.
 * У бита с номером index есть номер полки и номер клетки на ней.
 */
#include <stdio.h>
#include <stdbool.h>
#ifdef _WIN32
#include <windows.h>
#endif

#define N_BITS  100
#define N_BYTES 13   /* ШАГ 1: сколько байтов нужно для 100 битов? */ // 100/8=12,5
// получяет витрульный 2 мерный массив занимпет 13 колонок где в 1 колонек по 8 рядов

/* ШАГ 2: на какой полке и в какой клетке лежит бит?
 * Проверьте себя на бумаге: бит 0, бит 7, бит 8, бит 24. */
int get_row(int index)
{ /* TODO */ // сначяло я в get_row  24 / 8 но помто понял что это колонки и потом сделл 25/8=3.1 а ведь рельно 25 находится в ряду 0 и в колонке 3 и тут я понял что к чему  
    return index / 8; // 3
}
int get_col(int index)
{ /* TODO */ //надо 24 / 8
    return index % 8; // 0
}

/* ШАГ 3: включить и прочитать. Используйте get_row и get_col. */
void set_bit(unsigned char v[], int index)
{/* TODO */
    int row = get_row(index), col =  get_col(index);
    v[row] = v[row] | (1 << col);
    // printf("%d\n", v[row] | (1 << col));
}

bool get_bit(const unsigned char v[], int index)
{/* TODO */
    int row = get_row(index), col =  get_col(index);
    // return (v[row] >> col) & 1; // не получилось хотя col должен был дотащить 1 до бита в v[row] и сравнить их и если там одинаково то он был не изменился поэтому я сравнил его результат == v[row] а нет все правельно там не надо было закоментировать  set_bit(v, 10); set_bit(v, 99);
    return (v[row] & (1 << col)) == 1 << col; // не получилось хотя col должен был дотащить 1 до бита в v[row] и сравнить их и если там одинаково то он был не изменился поэтому я сравнил его результат == v[row] а нет все правельно там не надо было закоментировать  set_bit(v, 10); set_bit(v, 99);
}

/* ШАГ 4: выключить и переключить. */
void clear_bit(unsigned char v[], int index)
{/* TODO */
    int row = get_row(index), col =  get_col(index);
    // v[row] = (v[row] ^ (1 << col));// тут не там должен быть ^ а в toggle_bit 
    v[row] = (v[row] & ~(1 << col)); // тут я догодался иза того что я вспонил видео где говорил чтобы обнулить надо надобор 1111[0]111 и & сдетаь
    // printf("%d\n", v[row]);
}

void toggle_bit(unsigned char v[], int index)
{/* TODO */
    int row = get_row(index), col =  get_col(index);
    v[row] = (v[row] ^ (1 << col));
    // printf("%d\n", v[row]);
}

/* ШАГ 5: напечатать числа, которые встретились повторно.
 * Числа от 1 до 100, поэтому число x хранится в бите x - 1. */
void print_duplicates(const int numbers[], int count)
{/* TODO: пройти по массиву. Уже видели - напечатать, нет - запомнить */
    unsigned char seen[N_BYTES] = {0}; // тут 13 байт будет а в numbers  всего 9 меня это путает
    // почемуто мне кажется что мыдолжны работать с битами а тут байты тоесть
    // 3, 7, 15, 3, 100, 7, 42, 1, 100
    // 0, 0,  0, 1,   0, 1,  0, 0,   1 тут 9 бит тоесь это уже 2 байт 
    for (int i=0; i < count; i++){
        if (get_bit(seen, numbers[i])){
            printf("%d ", numbers[i]);
        }
        set_bit(seen, numbers[i]);
    }
}

int main(void)
{
#ifdef _WIN32
    SetConsoleOutputCP(65001);
#endif
    unsigned char v[N_BYTES] = {0};

    printf("байтов: %d (ждём 13)\n", N_BYTES);
    printf("бит 24: row %d, column %d (ждём 3 и 0)\n", get_row(24), get_col(24));

    set_bit(v, 10);
    set_bit(v, 99);
    printf("v[1]=%d v[12]=%d\n", v[1], v[12]);
    printf("биты 10, 11, 99: %d %d %d (ждём 1 0 1)\n",
           get_bit(v, 10), get_bit(v, 11), get_bit(v, 99));

    set_bit(v, 0);
    set_bit(v, 1);
    printf("биты 0, 1, 50: %d %d %d (ждём 1 1 0)\n",
        get_bit(v, 0), get_bit(v, 1), get_bit(v, 50));

    clear_bit(v, 10);
    clear_bit(v, 10); // почемуто стал 4 = v[row] = (v[row] ^ (1 << col));
    toggle_bit(v, 11);
    printf("биты 10, 11, 99: %d %d %d (ждём 0 1 1)\n",
           get_bit(v, 10), get_bit(v, 11), get_bit(v, 99));

    int numbers[] = {3, 7, 15, 3, 100, 7, 42, 1, 100};
    printf("повторы (ждём 3 7 100): ");
    print_duplicates(numbers, 9);
    printf("\n");
    return 0;
}