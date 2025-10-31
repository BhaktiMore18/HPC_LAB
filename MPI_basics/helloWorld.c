#include <stdio.h>
#include <mpi.h>

int main(int argc, char *argv[])
{
    int rank, size;

    // Initialize the MPI environment
    MPI_Init(&argc, &argv);

    // Get the total number of processes
    MPI_Comm_size(MPI_COMM_WORLD, &size);

    // Get the rank (ID) of each process
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);

    // Print Hello World from each process
    printf("Hello World from process %d out of %d processes\n", rank, size);

    // Finalize the MPI environment
    MPI_Finalize();

    return 0;
}
