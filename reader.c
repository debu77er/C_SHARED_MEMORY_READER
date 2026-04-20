#include <stdio.h>
#include <stdlib.h>
#include <fcntl.h>           // For O_CREAT, O_RDWR
#include <sys/mman.h>        // For shm_open, mmap
#include <sys/stat.h>        // For mode constants
#include <unistd.h>          // For close

#define SHM_NAME "/my_shared_memory"
#define SHM_SIZE 1024

//require linking against the real-time library -lrt

//gcc reader.c -o reader -lrt

int main() {
    // Open the existing shared memory object
    int shm_fd = shm_open(SHM_NAME, O_RDONLY, 0666);
    if (shm_fd == -1) {
        perror("shm_open");
        exit(EXIT_FAILURE);
    }

    // Map the shared memory into the process's address space
    void *shm_ptr = mmap(0, SHM_SIZE, PROT_READ, MAP_SHARED, shm_fd, 0);
    if (shm_ptr == MAP_FAILED) {
        perror("mmap");
        close(shm_fd);
        exit(EXIT_FAILURE);
    }

    // Read data from shared memory
    printf("Reader: Data from shared memory: %s", (char *)shm_ptr);

    // Cleanup
    munmap(shm_ptr, SHM_SIZE);
    close(shm_fd);
    // Optionally, unlink the shared memory after use
    // shm_unlink(SHM_NAME);

    return 0;
}
