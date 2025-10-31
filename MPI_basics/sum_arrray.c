#include <stdio.h>
#include <mpi.h>

int main(int argc, char *argv[])
{
    int rank, size;
    MPI_Init(&argc, &argv);
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);

    if (size != 2) {
        if (rank == 0) printf("Run this program with 2 processes.\n");
        MPI_Finalize();
        return 0;
    }

    int n = 8; // Size of array
    int A[8] = {1, 2, 3, 4, 5, 6, 7, 8}; // Example array
    int local_sum = 0, total_sum = 0;

    int half = n / 2;

    if (rank == 0) {
        // P0 sums first half
        for (int i = 0; i < half; i++)
            local_sum += A[i];

        // Receive sum from P1
        int sum_p1;
        MPI_Recv(&sum_p1, 1, MPI_INT, 1, 0, MPI_COMM_WORLD, MPI_STATUS_IGNORE);
        total_sum = local_sum + sum_p1;
        printf("Total sum of array elements = %d\n", total_sum);
    }
    else if (rank == 1) {
        // P1 sums second half
        for (int i = half; i < n; i++)
            local_sum += A[i];

        // Send sum to P0
        MPI_Send(&local_sum, 1, MPI_INT, 0, 0, MPI_COMM_WORLD);
    }

    MPI_Finalize();
    return 0;
}
