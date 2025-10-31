#include <stdio.h>
#include <mpi.h>

int main(int argc, char *argv[])
{
    int rank, size;
    MPI_Status status;
    int msg;

    MPI_Init(&argc, &argv);
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);

    if (size < 2) {
        printf("Run with at least 2 processes.\n");
        MPI_Finalize();
        return 0;
    }

    if (rank == 0) {
        // Process 0 tries to receive first, then send
        printf("Process 0 waiting to receive from Process 1...\n");
        MPI_Recv(&msg, 1, MPI_INT, 1, 0, MPI_COMM_WORLD, &status);
        printf("Process 0 received message from Process 1.\n");

        msg = 10;
        MPI_Send(&msg, 1, MPI_INT, 1, 0, MPI_COMM_WORLD);
        printf("Process 0 sent message to Process 1.\n");
    }
    else if (rank == 1) {
        // Process 1 also tries to receive first, then send
        printf("Process 1 waiting to receive from Process 0...\n");
        MPI_Recv(&msg, 1, MPI_INT, 0, 0, MPI_COMM_WORLD, &status);
        printf("Process 1 received message from Process 0.\n");

        msg = 20;
        MPI_Send(&msg, 1, MPI_INT, 0, 0, MPI_COMM_WORLD);
        printf("Process 1 sent message to Process 0.\n");
    }

    MPI_Finalize();
    return 0;
}
