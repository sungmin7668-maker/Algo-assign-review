#include <stdio.h>
#include <string.h>
#include <time.h>
#include <stdlib.h>

#define MAX_LENGTH 20
#define HASH_TABLE_SIZE 13

void make_random_str(char** str, int str_count) {
    for (int i = 0; i < str_count; i++) {
        int str_length = rand() % (MAX_LENGTH)+1;
        for (int c = 0; c < str_length; c++) {
            char random_char = rand() % ('z' - 'a' + 1) + 'a';
            str[i][c] = random_char;
        }
    }
}

void push_Hash(int* hashTable, int hashValue, int i, int* j, int* collision_count) {
    int new_hashValue = (hashValue + ((*j) * (*j))) % HASH_TABLE_SIZE;
    if (hashTable[new_hashValue] == -1) {
        hashTable[new_hashValue] = i;
    }
    //collision 발생
    else {
        (*collision_count) = (*collision_count) + 1;
        (*j) = (*j) + 1;
        if ((*j) == HASH_TABLE_SIZE) {
            printf("Table Overflow about str %d\n", i+1);
            return;
        }
        push_Hash(hashTable, hashValue, i, j, collision_count);
    }
}
void Hash(char** str, int* str_value, int* hashTable, int str_count, int* collision_count) {
    //문자열들을 문자의 아스키코드 합으로 변경
    for (int i = 0; i < str_count; i++) {
        int value = 0;
        char* pointer = str[i];
        while (*pointer != '\0') {
            value += *pointer;
            pointer++;
        }
        str_value[i] = value;
    }
    for (int i = 0; i < str_count; i++) {
        int hashValue = str_value[i] % HASH_TABLE_SIZE;//hashTable[hashValue]=i
        int j = 0;
        push_Hash(hashTable, hashValue, i, &j, collision_count);
    }

}

void print_str(char** str, int str_count) {
    printf("<Total data>\n");
    for (int i = 0; i < str_count; i++) {
        printf("%d : %s\n", i + 1, str[i]);
    }
    printf("\n");
}

void print_Hash(char** str, int* hashTable) {
    printf("<Hash Table>\n");
    for (int i = 0; i < HASH_TABLE_SIZE; i++) {
        if (hashTable[i] == -1) {//hashTable이 비어있다면
            printf("[%d] : \n", i);
        }
        else {
            int str_index = hashTable[i];
            printf("[%d] : %s\n", i, str[str_index]);
        }
    }
    printf("\n");
}

int main(int argc, char* argv[]) {
    if (argc != 2) {
        printf("Usage : %s <N>\n", argv[0]);
        return 1;
    }

    int str_count = atoi(argv[1]);
    if (str_count <= 0) {
        printf("Invalid input\n");
        return 1;
    }
    //동적할당 및 오류처리
    int* str_value = (int*)malloc(str_count * sizeof(int));
    if (str_value == NULL) {
        printf("allocation failed\n");
        return 1;
    }
    char** str = (char**)malloc(str_count * sizeof(char*));//동적할당도 '널 문자' 고려해서 +1 해서 공간을 할당
    if (str == NULL) {
        printf("allocation failed\n");
        free(str_value);
        return 1;
    }
    for (int i = 0; i < str_count; i++) {
        str[i] = (char*)calloc((MAX_LENGTH + 1), sizeof(char));
        if (str[i] == NULL) {
            free(str_value);
            for (int j = 0; j < i; j++) {
                free(str[j]);
            }
            free(str);
            printf("allocation failed\n");
            return 1;
        }
    }

    int hashTable[HASH_TABLE_SIZE];
    for (int i = 0; i < HASH_TABLE_SIZE; i++) {
        hashTable[i] = -1;
    }

    srand((unsigned int)time(NULL));
    make_random_str(str, str_count);

    //hash table은 문자열의 아스키코드 값 합으로 int로 설정
    //hash 함수가 문자열 배열 받아서 그 안에서 정수로 변환해서 해시테이블에 삽입
    //해시테이블에는 문자열 배열의 인덱스 삽입
    int collision_count = 0;
    Hash(str, str_value, hashTable, str_count, &collision_count);

    printf("-----------------------------------\n");
    //출력만
    print_str(str, str_count);
    print_Hash(str, hashTable);
    printf("collision : %d\n", collision_count);

    for (int i = 0; i < str_count; i++) {
        free(str[i]);
    }
    free(str);
    free(str_value);
}