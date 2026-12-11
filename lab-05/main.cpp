#include <iostream>
#include <cstdlib>
int main(){

    system("chcp 65001 > nul");

    /*Ч1. Указатели и адреса. Объявить переменную, вывести её адрес и значение через
     указатель на неё; изменить значение переменной через указатель и показать, 
    что изменение видно и через саму переменную.*/
    
    int p = 56;
    int*pointer = &p;
    std::cout<<"Адрес переменной через указатель: "<<pointer<<"\n"<<"Значение через указатель: "<<*pointer<<"\n";
    *pointer = 67;
    std::cout<<"Новое значение переменной p: "<<p<<"\n\n";

    /*Ч2. Динамический массив и арифметика указателей. Ввести размер N, 
    выделить массив через new[], заполнить, пройти по нему через указатель
    со смещением (*(p + i), без оператора []), вывести. Не забыть delete[].*/

    int N;
    std::cout<<"Введите размер N динамического массива для задания 2: \n";
    std::cin>>N;
    if(N<=0){
        std::cerr<<"N не может быть отрицательным или равен нулю, давай другое значение";
        return 1;
    }
    int* nums = new int[N];
    for (int i = 0; i<N; i++){
        std::cout<<"Введите значение "<<i<<" элемента:\n";
        std::cin>>*(nums+i);

    }
        for (int i = 0; i<N; i++){
        std::cout<<*(nums+i)<<" ";
    }
    delete [] nums;
    nums = nullptr;

    /*Ч3. new/delete против malloc/free. Выделить память под тот же тип данных 
    дважды: один раз через new/delete, второй раз через malloc/free 
    (с явным приведением возвращаемого void*). В README — чем один способ 
    отличается от другого.*/

    int* p1 = new int(67);
    int* p2 = (int*)malloc(sizeof(int));
    *p2=65;
    delete p1;
    p1=nullptr;
    free(p2);
    p2=nullptr;

    /*Ч4. Утечка и AddressSanitizer. Пример кода с забытым delete[].
    В финальной версии блок закомментирован, чтобы обычная сборка проходила
    без утечек. Чтобы увидеть, как LeakSanitizer её находит:
      1) раскомментировать две строки ниже;
      2) собрать с -DUSE_ASAN=ON;
      3) запустить — в конце программа выведет "LeakSanitizer: detected memory leaks".
    */

    // int* leakPtr = new int[100];
    // // delete[] leakPtr;  // забыли — утечка 400 байт
    std::cout << "\nЧ4: демонстрация утечки отключена (см. README, раздел Ч4).\n\n";

    /*Ч5. Константные указатели. На одном и том же указателе продемонстрировать
     const int* и int* const — в комментарии объяснить, 
     какую операцию каждый вариант запрещает (попробовать нарушить запрет и 
     посмотреть на ошибку компиляции, привести в README).*/

     int value1 = 52;
     int value2 = 521;
     const int* pointer1 = &value1; //указатель на константу. значение нельзя менять, адрес можно
     pointer1=&value2;
     std::cout << "Адрес: " << pointer1 << "\n";
     //*pointer1=5776; ведет к ошибке во время компиляции
     int* const pointer2 = &value1; //константный указатель. адрес нельзя менять, значение можно
    *pointer2=993;
     //pointer2=&value2; ведет к ошибке во время компиляции

    

    /*Ч6. enum class. Определить enum class из 3–4 значений (например, статус операции),
     использовать его в switch.*/
     
     enum class Status {ok, error, timeout, cancelled};
     Status s = Status::ok;
     switch(s){
        case Status::ok:
        std::cout<<"успех\n";
        break;
        case Status::error:
        std::cout<<"ошибка\n";
        break;
        case Status::timeout:
        std::cout<<"истекло время\n";
        break;
        case Status::cancelled:
        std::cout<<"отмена\n";
        break;
     }

    /*Ч7. Задача по варианту. Реализовать задачу (раздел 6) на динамическом массиве, 
    используя указатели и арифметику указателей там, где это уместно.
    Вариант 2: Развернуть динамический массив на месте двумя указателями 
    (с начала и с конца).*/
    
    int length;
    std::cout<<"Введите размер массива для задания 7 (вариант 2): \n";
    std::cin>>length;
    if(length<=0){
        std::cerr<<"длина массива не может быть отрицательной или равна нулю, давай другое значение";
        return 1;
    }
    int* arr = new int[length];
    for(int i=0; i<length; i++){
        std::cout<<"Введите значение "<<i<<" элемента:\n";
        std::cin>>*(arr+i);
    }

    std::cout<<"Массив до разворота: ";
    for(int i=0; i<length; i++){
        std::cout<<*(arr+i)<<" ";
    }
    std::cout<<"\n";

    // два указателя навстречу друг другу
    int* left  = arr;
    int* right = arr + length - 1;
    while(left < right){
        int temp = *left;
        *left = *right;
        *right = temp;
        left++;
        right--;
    }

    std::cout<<"Массив после разворота: ";
    for(int i=0; i<length; i++){
        std::cout<<*(arr+i)<<" ";
    }
    std::cout<<"\n";

    delete[] arr;
    arr = nullptr;

    return 0;
}