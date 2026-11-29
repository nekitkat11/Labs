#include <stdio.h>
#include <limits.h>

#define BUFsize 101
char memory[65536];
char data[256 * 1024];

//Вывод строки на экран
void print(char *text, int enter){
    for (char *i = text; *i != '\0'; i++){
        putchar(*i);
    }
    if (enter == 0){
        return;
    }
    putchar('\n');
}

//Проверка, состоит ли строка только из цифр
int isnumber(char  *text){
    if (text[0] == '\0'){
        return 0;
    }

    for (char *i = text;*i != '\0'; i++){
        if (*i < '0' || *i > '9'){
            return 0;
        }
    }
    return 1;
}

//Преобразование строки в целое число
unsigned long long printstr(char *text){
    unsigned long long value =0;
    for (char *i = text; *i != '\0';i++){
        unsigned long long digit = *i - '0'; //ASCII '0'-48

        if (value > (ULLONG_MAX - digit) /10 ){
            print("Переполение unsigned long long",1);
            return ULLONG_MAX;
        }
        value = value * 10 + digit;
    }
    return value;
}

//Преобразование из числа в строку
void numberinstr(char text[], unsigned long long value){
    int i =0;
    int m = 0;
    char temp[BUFsize];

    if (value == 0){
        text[0] = '0';
        text[1] = '\0';
        return;
    }

    while (value > 0 && i < BUFsize-1){
        temp[i] = (value % 10) + '0';
        value = value / 10;
        i++;
    }
    text[i] = '\0';

    //Разворот числа
    while(i>0){
        i--;
        text[m] = temp[i];
        m++;
    }
    text[m] = '\0';
}

//Очистка оставшейся части ввода
void clear(void){
    int c;
    while((c=getchar()) != '\n' && c != EOF);
}
//считывает строку с клавиатуры и записывает в buf[] 
int bufer(char buf[]){
    int c;
    int i = 0;

    while((c = getchar()) != '\n' && c != EOF){
        if (i >= BUFsize -1){
            clear();
            print("Слишком длинная строка. Максимум 100 символов",1);
            return -2;//слишком длинная строка
        }
        buf[i]=c;
        i++;
    }
    buf[i] = '\0';

    if (c == EOF && i == 0){
        return -1;
    }
        return 0;
}

//Шифрует цифры числа модели процессора
void shifr(char *proc, char val[]){
    int i = 0;
    int m = 0;

    while (val[i] != '\0'){
        int digit = val[i] - '0';
        int key = proc[m];
        int encryptdigit = (digit + key)%10;//Складывает цифру с кодом символа процессора и берёт остаток от дел на 10
        val[i] = encryptdigit + '0';
        i++;
        m++;

        if (proc[m] == '\0'){
            m = 0;
        }
    }
}

int main(void){
    setbuf(stdin,NULL);//Отключает буферизацию стандартного ввода

    unsigned long long n;
    unsigned long long sum = 0;

    char cpu_model[BUFsize];
    char sum_str[BUFsize];
    char buf[BUFsize];

    print("Модель процессора: ", 0);
    if (bufer(cpu_model) != 0){
        return 1;
    }
    if (cpu_model[0] == '\0'){
        print("Модель не указана",1);
        return 1;
    }
    print("Количество чисел для суммирования: ", 0);

    if (bufer(buf) != 0 || isnumber(buf) == 0){
        print("Некорректное значение",1);
        return 1;
    }
    n = printstr(buf);// "5" в 5

    if (n > 100000){
        print("Должно быть меньше 100.000",1);
        return 1;
    }
    //Вычисление суммы и запись данных в массивы
    for (unsigned long long i =1;i<=n; i++){
        sum += i;

        memory[i % 65536] = i % 256;
        data[i % (256*1024)] = ((sum + i)%256);
    }

    print("Незашифрованная сумма чисел: ",0);
    numberinstr(sum_str,sum);//Перевод суммы в строку
    print(sum_str,1);

    shifr(cpu_model,sum_str);
    print("Зашифрованная сумма чисел: ",0);
    print(sum_str,1);
    return 0;
}






































