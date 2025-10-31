#include <stdio.h>
#include <stdlib.h>
#include <mpi.h>

int main(int argc, char *argv[])
{
    int rank, size;
    MPI_Init(&argc, &argv);
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);

    int N = 500; // Matrix size NxN
    int *A = (int *)malloc(N * N * sizeof(int));
    int *B = (int *)malloc(N * N * sizeof(int));
    int *local_result;
    int local_rows, start_row, end_row;

    // Initialize matrices in root process
    if (rank == 0) {
        for (int i = 0; i < N; i++)
            for (int j = 0; j < N; j++) {
                A[i * N + j] = i + j + 1; // simple values
                B[i * N + j] = 1;         // all ones for simplicity
            }
    }

    // Broadcast matrix B to all processes
    MPI_Bcast(B, N * N, MPI_INT, 0, MPI_COMM_WORLD);

    // Scatter rows of matrix A among processes
    local_rows = N / size;
    start_row = rank * local_rows;
    end_row = (rank == size - 1) ? N : start_row + local_rows;

    local_result = (int *)malloc((end_row - start_row) * N * sizeof(int));

    // Broadcast matrix A rows to all processes
    MPI_Bcast(A, N * N, MPI_INT, 0, MPI_COMM_WORLD);

    // Synchronize before starting timer
    MPI_Barrier(MPI_COMM_WORLD);
    double start_time = MPI_Wtime();

    // Matrix-Matrix multiplication (row-wise)
    for (int i = start_row; i < end_row; i++) {
        for (int j = 0; j < N; j++) {
            local_result[(i - start_row) * N + j] = 0;
            for (int k = 0; k < N; k++) {
                local_result[(i - start_row) * N + j] += A[i * N + k] * B[k * N + j];
            }
        }
    }

    // Gather results in root process
    int *result = NULL;
    int *recvcounts = NULL;
    int *displs = NULL;
    if (rank == 0) {
        result = (int *)malloc(N * N * sizeof(int));
        recvcounts = (int *)malloc(size * sizeof(int));
        displs = (int *)malloc(size * sizeof(int));
        for (int i = 0; i < size; i++) {
            recvcounts[i] = (i == size - 1) ? (N - i * local_rows) * N : local_rows * N;
        }
        displs[0] = 0;
        for (int i = 1; i < size; i++) {
            displs[i] = displs[i - 1] + recvcounts[i - 1];
        }
    }

    MPI_Gatherv(local_result, (end_row - start_row) * N, MPI_INT,
                result, recvcounts, displs, MPI_INT,
                0, MPI_COMM_WORLD);

    // Stop timer
    MPI_Barrier(MPI_COMM_WORLD);
    double end_time = MPI_Wtime();

    if (rank == 0) {
        printf("Matrix-Matrix multiplication completed.\n");
        printf("Time taken with %d processes: %f seconds\n", size, end_time - start_time);
    }

    free(A);
    free(B);
    free(local_result);
    if (rank == 0) {
        free(result);
        free(recvcounts);
        free(displs);
    }

    MPI_Finalize();
    return 0;
}
