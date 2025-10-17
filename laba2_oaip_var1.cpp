#include <iostream>
#include <cctype>
#include <cstring>
using namespace std;

int main(){
    string temp_input;
    getline(cin, temp_input);

    char* dynamic_str = new char[temp_input.length() + 1];
    strcpy(dynamic_str, temp_input.c_str());

    for (char* p = dynamic_str; *p; p++){
        *p = tolower(*p);
    }

    char* words[10];
    int words_count = 0;

    char* str_copy = new char[temp_input.length() + 1];
    strcpy(str_copy, dynamic_str);

    char* token = strtok(str_copy, " ");

    while (token != nullptr && words_count < 10){
        words[words_count++] = token;
        token = strtok(nullptr, " ");
    }

    int count_start_a = 0;
    int min_length = 1000;
    int count_a_in_last = 0;
    int same_first_last = 0;

    for (int i = 0; i < words_count; i++){
        char* word = words[i];
        int len = strlen(word);
        if (word[0] == 'a') count_start_a++;

        if (len < min_length) min_length = len;

        if (i == words_count - 1){
            for (int j = 0; j < len; j++){
                if (word[j] == 'a') count_a_in_last++;
            }
        }

        if (word[0] == word[len - 1]) same_first_last++;
    }

    cout << "Количество слов, начинающихся с буквы a: " << count_start_a << endl;
    cout << "Длина самого короткого слова: " << min_length << endl;
    cout << "Количество букв a в последнем слове: " << count_a_in_last << endl;
    cout << "Замена всех букв в верхнем регистре на строчные: " << dynamic_str << endl;
    cout << "Количество слов, у которых совпадают первый и послений символы: " << same_first_last << endl;

    delete[] dynamic_str;
    delete[] str_copy;


    return 0;
}