#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int linearSelect(int* arr, int p, int r, int i);

void swap(int* a, int* b) {
	int temp = *a;
	*a = *b;
	*b = temp;
}

int compare_integers(const void* a, const void* b) {
	int arg1 = *(int*)a;
	int arg2 = *(int*)b;
	if (arg1 < arg2)return -1;
	else if (arg1 > arg2)return 1;
	else return 0;
}

void makeRandom(int* arr, int arr_length) {
	for (int i = 0; i < arr_length; i++) {
		arr[i] = rand() % (9999999 - 10 + 1) + 10;
	}
}

int find_middle(int* arr, int p, int r) {
	int n = r - p + 1;
	int cnt = 0;
	for (int g = p; g <= r; g = g + 5) {
		int rr = g + 4;
		if (rr > 4)rr = r;
		qsort(arr + g, rr - g + 1, sizeof(int), compare_integers);
		swap(&arr[p + cnt], &arr[g + (rr - g) / 2]);
		cnt++;
	}
	return linearSelect(arr, p, p + cnt - 1, (cnt + 1) / 2);
}

int partition(int* arr, int p, int r, int standard_value) {
	int standard_index = -1;
	for (int i = p; i <= r; i++) {
		if (arr[i] == standard_value) {
			standard_index = i;
			break;
		}
	}
	swap(&arr[standard_index], &arr[r]);

	int i = p - 1;
	for (int j = p; j <= r - 1; j++) {
		if (arr[j] < arr[r]) {
			i++;
			swap(&arr[i], &arr[j]);
		}
	}
	swap(&arr[i + 1], &arr[r]);
	return i + 1;
}

int linearSelect(int* arr, int p, int r, int i) {
	int n = r - p + 1;
	if (n <= 5) {
		qsort(arr + p, n, sizeof(int), compare_integers);
		return arr[p + i - 1];
	}

	int M = find_middle(arr, p, r);

	//partition
	int index = partition(arr, p, r, M);
	if (index - p + 1 == i)return M;
	else if (index - p + 1 < i)return linearSelect(arr, index + 1, r, i + p - index - 1);
	else return linearSelect(arr, p, index - 1, i);
}

int main(int argc, char* argv[]) {
	if (argc != 3) {
		printf("Usage : %s <N> <K>\n", argv[0]);
		return 1;
	}

	int n = atoi(argv[1]);
	int k = atoi(argv[2]);

	if (n <= 0 || k <= 0 || n < k) {
		printf("Input error\n");
		return 1;
	}

	printf("Number of elements : %d\n", n);

	int* arr = (int*)malloc(n * sizeof(int));
	int* copy = (int*)malloc(n * sizeof(int));

	if (arr == NULL || copy == NULL) {
		if (arr != NULL)free(arr);
		if (copy != NULL)free(copy);
		printf("allocation failed\n");
		return 1;
	}

	srand((unsigned int)time(NULL));
	makeRandom(arr, n);

	double total_time = 0.0;

	for (int i = 1; i <=10 ; i++) {
		printf("[Iteration #%d]\n", i);
		for (int i = 0; i < n; i++) {
			copy[i] = arr[i];
			printf("%d ", arr[i]);
		}
		printf("\n");
		clock_t st = clock();
		int ans = linearSelect(copy, 0, n - 1, k);
		clock_t ed = clock();

		double time = (double)(ed - st) / CLOCKS_PER_SEC;
		total_time += time;
		printf("%d ¹øÂ° element : %d\n", k, ans);

		printf("Elapsed time : %lf\n", time);
	}

	printf("------------------------\n");
	printf("Average elapsed time : %lf\n", total_time / 10);

	free(arr);
	free(copy);

}