#include <stdio.h>
#include <mpi.h>

int main(int argc, char *argv[])
{
    int rank, size;
    int send_data, recv_data;
    int next, prev;
    MPI_Status status;

    MPI_Init(&argc, &argv);
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);

    // Determine neighbors in a ring
    next = (rank + 1) % size;        // next process in the ring
    prev = (rank - 1 + size) % size; // previous process in the ring

    send_data = rank * 10; // each process sends its rank * 10

    // Blocking send & receive
    MPI_Send(&send_data, 1, MPI_INT, next, 0, MPI_COMM_WORLD);
    MPI_Recv(&recv_data, 1, MPI_INT, prev, 0, MPI_COMM_WORLD, &status);

    printf("Process %d sent %d to process %d and received %d from process %d\n",
           rank, send_data, next, recv_data, prev);

    MPI_Finalize();
    return 0;
}
