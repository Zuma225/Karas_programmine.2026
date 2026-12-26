#include <iostream>
#include <clocale>

int main(){

    setlocale(LC_ALL, "Russian");
    std::cout << "=================================" << std::endl;
    std::cout << "Arrays" << std::endl;
    std::cout << "=================================" << std::endl;

    /*

    int array[100] = {0};

    int n = 0;
    std::cin >> n;

    if (n < 1){
        std::cerr << "Not valid number of elements" << std::endl;
        return 1;
    }

    for (int i = 0; i < n; ++i){
        std::cin >> array[i];
    }
    
    int max = array[0];

    for (int i = 0; i < n; ++i){
        if(array[i] > max) {
            max = array[i];
        }
    }

    std::cout << max << std::endl;

    
    for (int i = 0; i < n-1; ++i){
        for(int j = i + 1; j < n; ++i){
            if (array[i] < array[j]) {
                int tmp = array[i];
                array[i] = array[j];
                array[j] = tmp;
            }
        }
    }

    */

    int n = 0;
    std::cin >> n;
    n = 7;
    unsigned int seq[10000] = {0};
    for (int i = 0; i < n; ++i){
        std::cin >> seq[i];
    }

    for (int i = 0; i < n; ++i){
        std::cout << seq[i];
    }


    return 0;
}