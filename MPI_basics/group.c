#include <stdio.h>
#include <mpi.h>

int main(int argc, char *argv[])
{
    int world_rank, world_size;
    MPI_Comm new_comm;
    int new_rank, new_size;
    int color;

    MPI_Init(&argc, &argv);
    MPI_Comm_rank(MPI_COMM_WORLD, &world_rank);
    MPI_Comm_size(MPI_COMM_WORLD, &world_size);

    // Only ranks 0–4 will be in the new communicator
    if (world_rank < 5)
        color = 1;   // include in new group
    else
        color = MPI_UNDEFINED;  // exclude from new group

    // Split the communicator based on color
    MPI_Comm_split(MPI_COMM_WORLD, color, world_rank, &new_comm);

    if (color == MPI_UNDEFINED)
    {
        printf("World rank %d --> not a member of the new communicator\n", world_rank);
    }
    else
    {
        MPI_Comm_rank(new_comm, &new_rank);
        MPI_Comm_size(new_comm, &new_size);
        printf("World rank %d --> rank %d in new communicator (group of %d)\n",
               world_rank, new_rank, new_size);
    }

    MPI_Finalize();
    return 0;
}
