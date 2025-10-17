#include <iostream>
#include <cstring>
#include <cctype>
#include <clocale>
using namespace std;

int main(){

    setlocale(LC_ALL, "ru_RU.UTF-8");

    string temp_input;
    getline(cin, temp_input);
    char* dynamic_str = new char[temp_input.length() + 1];
    strcpy(dynamic_str, temp_input.c_str());

    for (char* p = dynamic_str; *p; p++){
        *p = tolower(*p);
    }

    char** words = nullptr;
    int word_count = 0, word_capacity = 0;

    char* str_copy = new char[strlen(dynamic_str) + 1];
    strcpy(str_copy, dynamic_str);

    char* token = strtok(str_copy, " ");
    while (token != nullptr){
        if (word_capacity >= word_count){
            word_capacity = word_capacity == 0 ? 4 : word_capacity * 2;

            char** new_words = new char*[word_capacity];

            for (int i = 0; i < word_count; i++){
                new_words[i] = words[i];
            }
            delete[] words;
            words = new_words;
        }
        words[word_count++] = token;
        token = strtok(nullptr, " ");

    }

    char bv;
    cout << "Здайте букву: ";
    cin >> bv;
    int k;
    cout << "Слово на подсчета: ";
    cin.ignore(1000, '\n');
    cin >> k;

    int count_start_with_bv = 0;
    int min_length = 1000;
    int count_end_with_bv = 0;
    int count_bv_in_k = 0;
    int count_same = 0;

    for (int i = 0; i < word_count; i++){
        char* word = words[i];
        int len = strlen(word);

        if (word[0] == bv){ count_start_with_bv++; }
        if (len < min_length){ min_length = len; }
        if (word[len - 1] == bv){ count_end_with_bv++; }
        if (i == k){
            for (int i = 0; i < strlen(word); i++){
                if (word[i] == bv){ count_bv_in_k++; }
            }
        if (word[0] == word[len - 1]){ count_same++; }
        }

    }

    cout << "1. Слов на " << bv << ": " << count_start_with_bv << endl;
    cout << "2. Длина самого короткого слова: " << min_length << endl;
    cout << "3. Букв " << bv << " в слове " << k << ": " << count_end_with_bv << endl;
    cout << "4. Строка в нижнем регистре: " << dynamic_str << endl;
    cout << "5. Слов с одинаковыми концами и началом: " << count_same << endl;

    delete[] dynamic_str;
    delete[] str_copy;
    delete[] words;

    return 0;
}