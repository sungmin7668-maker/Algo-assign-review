#include <stdio.h>
#include <stdlib.h>
#include <string.h>
int maxValue(int x, int y) {
    if (x < y) return y;
    else return x;
}
void LCS(int** scoreMatrix, const char* arg1, const char* arg2) {
    int m = strlen(arg1) + 1;
    int n = strlen(arg2) + 1;

    for (int i = 0; i < m; i++) scoreMatrix[i][0] = 0;
    for (int j = 0; j < n; j++)scoreMatrix[0][j] = 0;

    for (int i = 1; i < m; i++) {
        for (int j = 1; j < n; j++) {
            if (arg1[i - 1] == arg2[j - 1]) scoreMatrix[i][j] = scoreMatrix[i - 1][j - 1] + 1;
            else scoreMatrix[i][j] = maxValue(scoreMatrix[i - 1][j], scoreMatrix[i][j - 1]);
        }
    }

}

int printLCS(int** scoreMatrix, char* X, char* Y) {
    int l1 = strlen(X);
    int l2 = strlen(Y);
    int max = scoreMatrix[l1][l2];
    int k = max - 1;
    char* LCS = (char*)calloc(max + 1, sizeof(char));
    if (LCS == NULL) return 1;

    typedef struct Match {
        int x;
        int y;
    }Match;

    Match* m = (Match*)malloc((max + 1) * sizeof(Match));
    if (m == NULL) {
        free(LCS);
        return 1;
    }
    m[0].x = 0;
    m[0].y = 0;

    while (l1 != 0 && l2 != 0) {
        if ((scoreMatrix[l1][l2] > scoreMatrix[l1 - 1][l2]) &&
            (scoreMatrix[l1][l2] > scoreMatrix[l1][l2 - 1]) &&
            (scoreMatrix[l1][l2] > scoreMatrix[l1 - 1][l2 - 1])) {
            LCS[k] = X[l1 - 1];
            m[k + 1].x = l1;
            m[k + 1].y = l2;
            k--;
            l1--;
            l2--;
        }
        else if ((scoreMatrix[l1][l2 - 1] > scoreMatrix[l1 - 1][l2]))
            l2--;
        else
            l1--;
    }
    int lnew = strlen(X) + strlen(Y) + 1;
    char newX[lnew];
    char newY[lnew];
    char middle[lnew];
    for (int i = 0; i < lnew; i++)middle[i] = ' ';
    //¿øº»
    int xid = 0;
    int yid = 0;
    //New
    int Nxid = 0;
    int Nyid = 0;

    for (int i = 0; i < max; i++) {
        int Xdiff = m[i + 1].x - m[i].x;
        int Ydiff = m[i + 1].y - m[i].y;

        int tmp = ((Xdiff > Ydiff) ? Ydiff : Xdiff) - 1;
        for (int t = 0; t < tmp; t++) {
            newX[Nxid++] = X[xid++];
            newY[Nyid++] = Y[yid++];
        }
        if (Xdiff > Ydiff) {
            for (int x = 0; x < Xdiff - Ydiff; x++) {
                newX[Nxid++] = X[xid++];
                newY[Nyid++] = '-';
            }
        }
        else {
            for (int y = 0; y < Ydiff - Xdiff; y++) {
                newX[Nxid++] = '-';
                newY[Nyid++] = Y[yid++];
            }
        }
        newX[Nxid++] = X[xid++];
        newY[Nyid] = Y[yid++];
        middle[Nyid++] = '|';
    }

    while (X[xid] != '\0') {
        newX[Nxid++] = X[xid++];
    }
    while (Y[yid] != '\0') {
        newY[Nyid++] = Y[yid++];
    }
    newX[Nxid] = '\0';
    newY[Nyid] = '\0';
    middle[maxValue(Nxid, Nyid)] = '\0';


    printf("Number of matched chars: %d\n", max);
    printf("%s\n", newX);
    printf("%s\n", middle);
    printf("%s\n", newY);

    free(LCS);
    free(m);

    return 0;
}

int main(int argc, char* argv[]) {
    if (argc != 3) {
        printf("Usage : %s <str> <str>\n", argv[1]);
        return 1;
    }

    int m = strlen(argv[1]) + 1;
    int n = strlen(argv[2]) + 1;

    int** scoreMatrix = (int**)malloc(m * sizeof(int*));
    if (scoreMatrix == NULL) {
        printf("'scoreMatrix allocation failed\n");
        return 1;
    }
    for (int i = 0; i < m; i++) {
        scoreMatrix[i] = (int*)malloc(n * sizeof(int));
        if (scoreMatrix[i] == NULL) {
            printf("scoreMatrix allocation failed\n");
            for (int j = 0; j < i; j++)free(scoreMatrix[j]);
            free(scoreMatrix);
            return 1;
        }
    }

    LCS(scoreMatrix, argv[1], argv[2]);

    int result = printLCS(scoreMatrix, argv[1], argv[2]);

    for (int i = 0; i < m; i++) {
        free(scoreMatrix[i]);
    }
    free(scoreMatrix);

    if (result == 1) {
        printf("printLCS allocation failed\n");
        return 1;
    }



    return 0;
}