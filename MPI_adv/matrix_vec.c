#include <stdio.h>
#include <stdlib.h>
#include <mpi.h>

int main(int argc, char *argv[])
{
    int rank, size;
    MPI_Init(&argc, &argv);
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);

    int N = 8; // Size of matrix NxN and vector
    int *matrix = (int *)malloc(N * N * sizeof(int)); // allocate matrix for all ranks
    int vector[N];
    int local_rows, start_row, end_row;

    // Initialize matrix and vector only in root process
    if (rank == 0) {
        printf("Matrix:\n");
        for (int i = 0; i < N; i++) {
            for (int j = 0; j < N; j++) {
                matrix[i * N + j] = i + j + 1; // simple test values
                printf("%d ", matrix[i * N + j]);
            }
            printf("\n");
        }

        printf("Vector:\n");
        for (int i = 0; i < N; i++) {
            vector[i] = i + 1;
            printf("%d ", vector[i]);
        }
        printf("\n");
    }

    // Broadcast matrix and vector to all processes
    MPI_Bcast(matrix, N * N, MPI_INT, 0, MPI_COMM_WORLD);
    MPI_Bcast(vector, N, MPI_INT, 0, MPI_COMM_WORLD);

    // Divide matrix rows among processes
    local_rows = N / size;
    start_row = rank * local_rows;
    end_row = (rank == size - 1) ? N : start_row + local_rows; // last process may take extra rows

    int *local_result = (int *)malloc((end_row - start_row) * sizeof(int));

    // Synchronize before starting timer
    MPI_Barrier(MPI_COMM_WORLD);
    double start_time = MPI_Wtime();

    // Each process multiplies its assigned rows with the vector
    for (int i = start_row; i < end_row; i++) {
        local_result[i - start_row] = 0;
        for (int j = 0; j < N; j++) {
            local_result[i - start_row] += matrix[i * N + j] * vector[j];
        }
    }

    // Gather results in root process
    int *result = NULL;
    int *recvcounts = NULL;
    int *displs = NULL;

    if (rank == 0) {
        result = (int *)malloc(N * sizeof(int));
        recvcounts = (int *)malloc(size * sizeof(int));
        displs = (int *)malloc(size * sizeof(int));
        for (int i = 0; i < size; i++) {
            recvcounts[i] = N / size;
        }
        recvcounts[size - 1] = N - (N / size) * (size - 1); // last process may take extra rows
        displs[0] = 0;
        for (int i = 1; i < size; i++) {
            displs[i] = displs[i - 1] + recvcounts[i - 1];
        }
    }

    MPI_Gatherv(local_result, end_row - start_row, MPI_INT,
                result, recvcounts, displs, MPI_INT,
                0, MPI_COMM_WORLD);

    // Synchronize and stop timer
    MPI_Barrier(MPI_COMM_WORLD);
    double end_time = MPI_Wtime();

    if (rank == 0) {
        printf("Result of Matrix-Vector Multiplication:\n");
        for (int i = 0; i < N; i++) {
            printf("%d ", result[i]);
        }
        printf("\n");

        printf("Time taken with %d processes: %f seconds\n", size, end_time - start_time);
    }

    // Free memory
    free(matrix);
    free(local_result);
    if (rank == 0) {
        free(result);
        free(recvcounts);
        free(displs);
    }

    MPI_Finalize();
    return 0;
}
