#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <fcntl.h>           // For O_CREAT, O_RDWR
#include <sys/mman.h>        // For shm_open, mmap
#include <sys/stat.h>        // For mode constants
#include <unistd.h>          // For ftruncate

//require linking against the real-time library -lrt

//gcc writer.c -o writer -lrt

#define SHM_NAME "/my_shared_memory"
#define SHM_SIZE 1024

int main() {
    // Create or open the shared memory object
    int shm_fd = shm_open(SHM_NAME, O_CREAT | O_RDWR, 0666);
    if (shm_fd == -1) {
        perror("shm_open");
        exit(EXIT_FAILURE);
    }

    // Configure the size of the shared memory
    if (ftruncate(shm_fd, SHM_SIZE) == -1) {
        perror("ftruncate");
        close(shm_fd);
        shm_unlink(SHM_NAME);
        exit(EXIT_FAILURE);
    }

    // Map the shared memory into the process's address space
    void *shm_ptr = mmap(0, SHM_SIZE, PROT_WRITE, MAP_SHARED, shm_fd, 0);
    if (shm_ptr == MAP_FAILED) {
        perror("mmap");
        close(shm_fd);
        shm_unlink(SHM_NAME);
        exit(EXIT_FAILURE);
    }

    // Write data to shared memory
    const char *message = "Hello from writer!";
    strncpy((char *)shm_ptr, message, SHM_SIZE);

    printf("Writer: Data written to shared memory.\n");

    // Cleanup
    munmap(shm_ptr, SHM_SIZE);
    close(shm_fd);
    // Do not unlink here; keep shared memory for reader

    return 0;
}
