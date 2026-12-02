#include <stdio.h>
#include <math.h>

#define MAX_SIZE 10
#define EPS 1e-9

int binarySearchFirstRow(double A[MAX_SIZE][MAX_SIZE], int n, double x) {
    int L = 0;
    int R = n - 1;
    int mid;

    while (L < R) {
        mid = (L + R) / 2;
        if (A[0][mid] > x + EPS) {
            L = mid + 1;
        } else {
            R = mid;
        }
    }

    if (fabs(A[0][R] - x) <= EPS) {
        return R;
    }
    return -1;
}


int binarySearchLastCol(double A[MAX_SIZE][MAX_SIZE], int m, int n, double x) {
    int L = 0;
    int R = m - 1;
    int mid;

    while (L < R) {
        mid = (L + R) / 2;
        if (A[mid][n - 1] > x + EPS) {
            L = mid + 1;
        } else {
            R = mid;
        }
    }

    if (fabs(A[R][n - 1] - x) <= EPS) {
        return R;
    }
    return -1;
}


int main(void) {
    int m, n;
    double A[MAX_SIZE][MAX_SIZE];
    double x;

    printf("Enter matrix dimensions m and n (>0, <=%d): ", MAX_SIZE);
    if (scanf("%d %d", &m, &n) != 2 || m < 1 || m > MAX_SIZE || n < 1 || n > MAX_SIZE) {
        printf("Error: invalid matrix dimensions.\n");
        return 1;
    }

    printf("Enter elements of matrix:\n");
    for (int i = 0; i < m; i++) {
        for (int j = 0; j < n; j++) {
            if (scanf("%lf", &A[i][j]) != 1) {
                printf("Error: invalid element input.\n");
                return 1;
            }
        }
    }

    printf("\nEnter real number to search: ");
    if (scanf("%lf", &x) != 1) {
        printf("Error: invalid value of x.\n");
        return 1;
    }

    int colIdx = binarySearchFirstRow(A, n, x);
    if (colIdx != -1) {
        printf("\nFirst row (row 0): %.2f FOUND at A[0][%d].\n",
               x, colIdx);
    } else {
        printf("\nFirst row (row 0): %.2f NOT FOUND.\n", x);
    }

    int rowIdx = binarySearchLastCol(A, m, n, x);
    if (rowIdx != -1) {
        printf("Last column (col %d): %.2f FOUND at A[%d][%d]\n",
               n - 1, x, rowIdx, n - 1);
    } else {
        printf("Last column (col %d): %.2f NOT FOUND.\n", n - 1, x);
    }

    return 0;
}