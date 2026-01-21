#define _CRT_SECURE_NO_WARNINGS

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int linearSelect(int* copy, int p, int r, int i);

void swap(int* a, int* b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}

int find_index(int* copy, int p, int r, int value) {
    for (int i = p; i <= r; i++) {
        if (copy[i] == value)
            return i;
    }
    return r;
}

void make_Random(int* arr, int n) {
    for (int i = 0; i < n; i++) {
        arr[i] = rand() % (9999999 - 10 + 1) + 10;
    }
}

int compare_integers(const void* a, const void* b) {
    int arg1 = *(int*)a;
    int arg2 = *(int*)b;

    if (arg1 < arg2)return -1;
    else if (arg1 > arg2)return 1;
    else return 0;
}

int find_middle(int* copy, int p, int r) {
    int n = r - p + 1;
    if (n <= 5) {
        int* p_pointer = copy + p;//p가 가리키는 것
        qsort(p_pointer, n, sizeof(int), compare_integers);
        return *(p_pointer + ((r - p) / 2));
    }
    //copy의 순서가 계속 바뀌는데 괜찬은 건가?
    //중앙값들 앞으로 정렬
    int cnt = 0;
    for (int g = p; g <= r; g += 5) {
        int rr = g + 4;
        if (rr > r)rr = r;
        int* g_pointer = copy + g;
        qsort(g_pointer, rr - g + 1, sizeof(int), compare_integers);
        int mid_index = (g + rr) / 2;


        swap(&copy[p+cnt], &copy[mid_index]);
        cnt++;
    }
    return linearSelect(copy, p, p + cnt - 1, (cnt + 1) / 2);
}

int partition(int* copy, int p, int r, int pivot) {
    int pivot_index = find_index(copy, p, r, pivot);
    swap(&copy[pivot_index], &copy[r]);
    int i = p - 1;
    for (int j = p; j <= r - 1; j++) {
        if (copy[j] < pivot) {
            i++;
            swap(&copy[i], &copy[j]);
        }
    }
    swap(&copy[i + 1], &copy[r]);
    return i + 1;
}

int linearSelect(int* copy, int p, int r, int i) {
    //원소의 총 수가 5개 이하면 i번째 찾고 종료
    int n = r - p + 1;
    if (n <= 5) {
        int* p_pointer = copy + p;//p가 가리키는 것
        qsort(p_pointer, n, sizeof(int), compare_integers);
        return *(p_pointer + i - 1);
    }
    //중앙값찾고
    int M = find_middle(copy, p, r);
    //partition
    int k = partition(copy, p, r, M);
    int kk = k - p + 1;
    if (kk == i) return M;
    else if (kk < i) return linearSelect(copy, k + 1, r, i - kk);
    else return linearSelect(copy, p, k - 1, i);
}

void print_time(double sec) {
    long totalMs = (long)(sec * 1000 + 0.5);//0.5는 double에서 long으로 캐스팅 시 문제점 보완
    int h = (int)(totalMs / (1000 * 3600));
    totalMs = totalMs % (1000 * 3600);
    int m= (int)(totalMs / (1000 * 60));
    totalMs = totalMs % (1000 * 60);
    int s = (int)(totalMs / 1000);
    int ms = (int)(totalMs % 1000);
    printf("Elaspsed time: %02d : %02d : %02d : %02d\n", h, m, s, ms);
}

int main(int argc, char* argv[]) {
    //인자개수 제대로 받았는지
    if (argc != 3) {
        printf("Usage: %s <N> <K>\n", argv[0]);//어떻게 사용해야하는지 가이드 / <N> : 데이터 전체 개수, <K> : 특정조건의 값 또는 인덱스
        return 1;//비정상종료
    }
    int n = atoi(argv[1]);
    int k = atoi(argv[2]);

    if (n <= 0 || k <= 0 || n < k) {
        printf("Invaild input\n");
        return 1;
    }

    srand((unsigned int)time(NULL));
    printf("Number of element: %d\n", n);

    int* arr = (int*)malloc(n * sizeof(int));
    int* copy = (int*)malloc(n * sizeof(int));

    if (arr == NULL || copy == NULL) {
        printf("allocation fail\n");
        return 1;
    }

    double total_sec = 0.0;
    for (int i = 1; i <= 10; i++) {
        printf("[Iteration #%d]\n", i);
        make_Random(arr, n);//arr에 랜덤상수 생성
        for (int j = 0; j < n; j++) {
            copy[j] = arr[j];
            printf("%d ", arr[j]);
        }
        printf("\n");

        //linearSelect
        clock_t st = clock();
        int ans = linearSelect(copy, 0, n - 1, k);
        clock_t ed = clock();
        printf("%d번째 element: %d\n", k, ans);

        double sec = (double)(ed - st) / CLOCKS_PER_SEC;
        total_sec += sec;

        print_time(sec);

    }

    free(copy);
    free(arr);
}

