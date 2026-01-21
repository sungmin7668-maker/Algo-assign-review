#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define ARR_SIZE 100

typedef struct PRINTARR {
	char print_arg1[ARR_SIZE];
	char print_middle[ARR_SIZE];
	char print_arg2[ARR_SIZE];
}PRINTARR;

int maxValue(int x, int y) {
	if (x < y) return y;
	else return x;
}

void swap(char* a, char* b) {
	char temp = *a;
	*a = *b;
	*b = temp;
}

void print_fuction(PRINTARR* print_arr) {
	int length = strlen(print_arr->print_arg1);
	//앞뒤 전환
	for (int i = 0; i < length / 2; i++) {
		swap(&(print_arr->print_arg1[i]), &(print_arr->print_arg1[length - 1 - i]));
		swap(&(print_arr->print_arg2[i]), &(print_arr->print_arg2[length - 1 - i]));
		swap(&(print_arr->print_middle[i]), &(print_arr->print_middle[length - 1 - i]));
	}

	printf("%s\n", print_arr->print_arg1);
	printf("%s\n", print_arr->print_middle);
	printf("%s\n", print_arr->print_arg2);

}

void LCS(int** scoreMatrix, int m, int n, const char* arg1,const char* arg2) {
	for (int i = 0; i <= m; i++) scoreMatrix[i][0] = 0;
	for (int j = 0; j <= n; j++)scoreMatrix[0][j] = 0;

	for (int i = 1; i <= m; i++) {
		for (int j = 1; j <= n; j++) {
			if (arg1[i-1] == arg2[j-1]) scoreMatrix[i][j] = scoreMatrix[i - 1][j - 1] + 1;
			else scoreMatrix[i][j] = maxValue(scoreMatrix[i - 1][j], scoreMatrix[i][j - 1]);
		}
	}

}

void LCS_backtracking(int** Matrix, int m, int n, 
	const char* arg1, const char* arg2, PRINTARR* print_arr) {
	//맨 끝값은 arg1[i-1]==Matrix[i]
	int arg1_index = 0;
	int middle_index = 0;
	int arg2_index = 0;
	int i = m;
	int j = n;
	int i_stack = 0;
	int j_stack = 0;
	
	while (i != 0 || j != 0) {
		//Q3. i==0 || j==0
		
		//
		if ((i==0||j==0)||
			((Matrix[i][j] > Matrix[i - 1][j]) &&
			 (Matrix[i][j] > Matrix[i][j - 1]) &&
			 (Matrix[i][j] > Matrix[i - 1][j - 1]))) {
			for (int x = i_stack; x > 0; x--) {
				print_arr->print_arg1[arg1_index] = arg1[i - 1 + x];//F
				arg1_index++;
			}
			for (int y = j_stack; y > 0; y--) {
				print_arr->print_arg2[arg2_index] = arg2[j - 1 + y];
				arg2_index++;
			}
			//'-' 채우기, middle 에 '|'채우기
			if (i_stack > j_stack) {
				for (int k = 0; k < i_stack - j_stack; k++) {
					print_arr->print_arg2[arg2_index] = '-';
					arg2_index++;
				}
				for (int p = 0; p < i_stack; p++) {
					print_arr->print_middle[middle_index] = ' ';
					middle_index++;
				}
			}
			else if (i_stack < j_stack) {
				for (int k = 0; k < j_stack - i_stack; k++) {
					print_arr->print_arg1[arg1_index] = '-';
					arg1_index++;
				}
				for (int p = 0; p < j_stack; p++) {
					print_arr->print_middle[middle_index] = ' ';
					middle_index++;
				}
			}
			if (i == 0) {
				while (j!=0) {
					print_arr->print_arg1[arg1_index] = '-';
					print_arr->print_arg2[arg2_index] = arg2[j - 1];
					print_arr->print_middle[middle_index] = ' ';
					arg1_index++;
					arg2_index++;
					middle_index++;
					j--;
				}
				break;
			}
			else if(j == 0) {
				while (i != 0) {
					print_arr->print_arg1[arg1_index] = arg1[i - 1];
					print_arr->print_arg2[arg2_index] = '-';
					print_arr->print_middle[middle_index] = ' ';
					arg1_index++;
					arg2_index++;
					middle_index++;
					i--;
				}
				break;
			}
			print_arr->print_arg1[arg1_index] = arg1[i - 1];
			print_arr->print_arg2[arg2_index] = arg2[j - 1];
			print_arr->print_middle[middle_index] = '|';
			arg1_index++;
			arg2_index++;
			middle_index++;
			i--;
			j--;
			i_stack = 0;
			j_stack = 0;
		}
		else if (Matrix[i][j] == Matrix[i][j - 1]) {
			j--;
			j_stack++;
		}
		else {
			i--;
			i_stack++;
		}
	}
}

int main(int argc, char* argv[]) {
	if (argc != 3) {
		printf("Usage : %s <str> <str>\n", argv[1]);
		return 1;
	}
	
	int m = strlen(argv[1]);
	int n = strlen(argv[2]);
	
	int** scoreMatrix = (int**)malloc((m + 1) * sizeof(int*));
	if (scoreMatrix == NULL) {
		printf("'scoreMatrix allocation failed\n");
		return 1;
	}
	for (int i = 0; i <= m; i++) {
		scoreMatrix[i] = (int*)malloc((n + 1) * sizeof(int));
		if (scoreMatrix[i] == NULL) {
			printf("scoreMatrix allocation failed\n");
			for (int j = 0; j < i; j++)free(scoreMatrix[j]);
			free(scoreMatrix);
			return 1;
		}
	}
	
	LCS(scoreMatrix, m, n, argv[1], argv[2]);

	PRINTARR* print_arr = (PRINTARR*)calloc(1, sizeof(PRINTARR));
	if (print_arr == NULL) {
		printf("print_arr allocation failed\n");
		for (int i = 0; i <= m; i++)free(scoreMatrix[i]);
		free(scoreMatrix);
		return 1;
	}

	LCS_backtracking(scoreMatrix, m, n, argv[1], argv[2], print_arr);
	
	printf("Number of matched chars: %d\n", scoreMatrix[m][n]);

	print_fuction(print_arr);

	for (int i = 0; i <= m; i++) {
		free(scoreMatrix[i]);
	}
	free(scoreMatrix);;
	free(print_arr);

	return 0;
}
