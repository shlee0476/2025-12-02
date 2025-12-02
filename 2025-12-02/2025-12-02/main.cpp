#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 3

void PrintMatrix(const int arr[SIZE][SIZE], const char* description) {
    printf("--- %s (%dx%d) ---\n", description, SIZE, SIZE);
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            printf("%5d", arr[i][j]);
        }
        printf("\n");
    }
    printf("---------------------------\n");
}

void AddMatrix(const int A[SIZE][SIZE], const int B[SIZE][SIZE], int R[SIZE][SIZE]) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            R[i][j] = A[i][j] + B[i][j];
        }
    }
}

void SubtractMatrix(const int A[SIZE][SIZE], const int B[SIZE][SIZE], int R[SIZE][SIZE]) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            R[i][j] = A[i][j] - B[i][j];
        }
    }
}

void ScalarMultiplyMatrix(const int A[SIZE][SIZE], int scalar, int R[SIZE][SIZE]) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            R[i][j] = A[i][j] * scalar;
        }
    }
}

void MultiplyMatrix(const int A[SIZE][SIZE], const int B[SIZE][SIZE], int R[SIZE][SIZE]) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            R[i][j] = 0;
            for (int k = 0; k < SIZE; k++) {
                R[i][j] += A[i][k] * B[k][j];
            }
        }
    }
}

int Determinant3x3(const int A[SIZE][SIZE]) {
    int det;

    det = A[0][0] * (A[1][1] * A[2][2] - A[1][2] * A[2][1])
        - A[0][1] * (A[1][0] * A[2][2] - A[1][2] * A[2][0])
        + A[0][2] * (A[1][0] * A[2][1] - A[1][1] * A[2][0]);

    return det;
}

void CheckInverse(const int A[SIZE][SIZE]) {
    int det = Determinant3x3(A);

    printf("\n[역행렬 존재 가능성 확인]\n");
    printf("행렬식 (Determinant) 값: %d\n", det);

    if (det != 0) {
        printf("-> 행렬식 값이 0이 아니므로 역행렬 계산이 '가능한' 상태입니다.\n");
    }
    else {
        printf("-> 행렬식 값이 0이므로 역행렬 계산이 '불가능한' 상태입니다.\n");
    }
}

int main() {
    srand((unsigned int)time(NULL));

    int matrixA[SIZE][SIZE];
    int matrixB[SIZE][SIZE];
    int scalar;
    int resultMatrix[SIZE][SIZE];

    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            matrixA[i][j] = rand() % 10 - 5;
            matrixB[i][j] = rand() % 10 - 5;
        }
    }
    scalar = rand() % 5 + 1;

    PrintMatrix(matrixA, "행렬 A");
    PrintMatrix(matrixB, "행렬 B");

    printf("--- 스칼라 K ---\n");
    printf("스칼라 값: %d\n", scalar);
    printf("---------------------------\n");

    AddMatrix(matrixA, matrixB, resultMatrix);
    PrintMatrix(resultMatrix, "A + B (덧셈)");

    SubtractMatrix(matrixA, matrixB, resultMatrix);
    PrintMatrix(resultMatrix, "A - B (뺄셈)");

    ScalarMultiplyMatrix(matrixA, scalar, resultMatrix);
    PrintMatrix(resultMatrix, "K * A (스칼라 곱셈)");

    MultiplyMatrix(matrixA, matrixB, resultMatrix);
    PrintMatrix(resultMatrix, "A * B (행렬 곱셈)");

    CheckInverse(matrixA);

    CheckInverse(matrixB);

    return 0;
}