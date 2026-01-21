#define _CRT_SECURE_NO_WARNINGS
#define MAX 9999999
#define MIN 10
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void random_int(int* arr, int element_count) {
    for (int i = 0; i < element_count; i++) {
        arr[i] = ((long long)rand() * rand()) % (MAX - MIN + 1) + MIN;
    }
}

int compare_integers(const void* a, const void* b) {
    int arg1 = *(int*)a;
    int arg2 = *(int*)b;

    if (arg1 < arg2)return -1;
    else if (arg1 > arg2)return 1;
    else return 0;
}

void make_middleValueArr(int* arr, int* middle_value_arr, int group_count, int last_group_size) {
    for (int i = 0; i < group_count; i++) {
        int arr_copy[5];

        //마지막 그룹
        if (i == group_count - 1) {
            for (int j = 0; j < last_group_size; j++) {
                arr_copy[j] = arr[i * 5 + j];
            }
            qsort(arr_copy, last_group_size, sizeof(int), compare_integers);
            middle_value_arr[i] = arr_copy[last_group_size / 2];
        }
        //나머지 그룹
        else {
            for (int j = 0; j < 5; j++) {
                arr_copy[j] = arr[i * 5 + j];
            }
            qsort(arr_copy, 5, sizeof(int), compare_integers);
            middle_value_arr[i] = arr_copy[2];
        }
    }
}

int find_index(int* arr, int value, int arr_count) {
    for (int i = 0; i < arr_count; i++) {
        if (value == arr[i])
            return i;
    }
}

void change_element(int* arr_temp, int i, int j) {
    if (i == j)
        return;
    int temp = arr_temp[i];
    arr_temp[i] = arr_temp[j];
    arr_temp[j] = temp;
}

int partition(int* arr_temp, int p, int r, int standard_value) {
    int i = p - 1;
    for (int j = p; j < r; j++) {
        if (arr_temp[j] < standard_value) {
            i++;
            int temp = arr_temp[i];
            arr_temp[i] = arr_temp[j];
            arr_temp[j] = temp;
        }
    }
    int temp = arr_temp[i + 1];
    arr_temp[i + 1] = arr_temp[r];
    arr_temp[r] = temp;
    return i + 1;
}
//arr[p]~arr[r] 에서 i 번째 찾기
//r+1 이 element_count
int linearSelect(int* arr, int p, int r, int i) {
    int answer; //i번째 값
    if (r < 5) {
        qsort(arr, r + 1, sizeof(int), compare_integers);
        answer = arr[i - 1];
        return answer;
    }

    int group_count = ((r + 1) / 5) + 1;//중앙값 개수
    int last_group_size = (r + 1) % 5;

    int* middle_value_arr = (int*)malloc(group_count * sizeof(int));//중앙값들 배열

    make_middleValueArr(arr, middle_value_arr, group_count, last_group_size);

    int MiddleValue = linearSelect(middle_value_arr, 0, group_count - 1, (group_count / 2) + 1);//M 선택(중앙값들의 중앙값)
    int middleValue_index = find_index(arr, MiddleValue, r + 1);//M의 인덱스 찾기
    //partition
    int* arr_temp = (int*)malloc((r + 1) * sizeof(int));//partition 을 대비한 복사본
    for (int i = 0; i < (r + 1); i++) {
        arr_temp[i] = arr[i];
    }
    change_element(arr_temp, middleValue_index, r);//마지막 원소와 M 교환

    int partition_index = partition(arr_temp, p, r, MiddleValue);

    if ((partition_index + 1) == i)
        return MiddleValue;
    else if ((partition_index + 1) < i)
        return linearSelect(arr_temp, partition_index + 1, r, i - partition_index - 1);
    else
        return linearSelect(arr_temp, p, partition_index - 1, i);


    free(middle_value_arr);
    free(arr_temp);

}
void iteration(int element_count, int find_th, double* total_time) {
    int* arr = (int*)malloc(element_count * sizeof(int));//10~100만 단위의 수가 담길 배열, 원본
    
    random_int(arr, element_count); //랜덤 정수 생성

    for (int i = 1; i <= 10; i++) {
        printf("[Iteration #%d]\n", i);
        for (int j = 0; j < element_count; j++) {
            printf("%d ", arr[j]);
        }
        printf("\n");

        //find_th 번째 찾기
        int answer;
        clock_t start, end;
        double elapsed_time;
        //시간 측정
        start = clock();

        answer = linearSelect(arr, 0, element_count - 1, find_th);
        end = clock();
        elapsed_time = (double)(end - start) / CLOCKS_PER_SEC;
        printf("%d 번째 element: %d\n", find_th, answer);
        printf("Elapsed time: %.9lf\n", elapsed_time);

        *(total_time) += elapsed_time;

    }

    free(arr);
}

int main(int argc, char* argv[]) {
    int element_count = atoi(argv[1]);
    int find_th = atoi(argv[2]);
    double total_time = (double)0;
    printf("Number of elements: %d\n", element_count);

    srand((unsigned int)time(NULL));//실행마다 다른 난수, rand() 는 0~RAND_MAX(32767)까지

    iteration(element_count, find_th, &total_time);

    printf("----------------------------------\n");
    printf("Average elapsed time : %.9lf\n", total_time / 10);
}