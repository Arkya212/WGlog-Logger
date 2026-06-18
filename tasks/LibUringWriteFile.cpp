/*
Summary of what is written:
- io_uring_queue_init allocates shared memory rings between user space and the kernel. 
- io_uring_queue_exit is mandatory to free that memory and prevent leaks.
- io_uring_get_sqe fetches a blank ticket (slot), io_uring_prep_write fills out the job details, 
    and io_uring_submit pushes it to the kernel to begin execution. The lifecycles of sqe thus ends after submit.

- io_uring_wait_cqe blocks your thread until the kernel finishes the job. 
    io_uring_cqe_seen is crucial because it tells the ring, to re-use the slot after read of the slot by kernel is done

- The ring must remain open the entire time. If you call io_uring_queue_exit while a bg write is still running, 
    the kernel will lose its reference to your memory buffers, causing a crash or data loss.

- cqe->res doesn't just tell you if it is complete; it holds the actual result of the operation. 
    For a write, it contains the number of bytes successfully written (e.g., 21), 
    or a negative error code (like -EBADF if the file descriptor was invalid).

- So in the code we have 8 slots but we use only 1 slot to push the data and write to file.
    io_uring_prep_write(sqe, fd, data, strlen(data), 0); starts writing data from fd from offset 0 of the file fd
*/

#include <liburing.h>
#include <fmt/core.h>
#include <fcntl.h>
#include <unistd.h>
#include <cstring>
#include <stdexcept>

int main() {
    struct io_uring ring;
    int ret = io_uring_queue_init(8, &ring, 0);
    if (ret < 0) {
        fmt::print("io_uring_queue_init failed: {}\n", strerror(-ret));
        return 1;
    }
    fmt::print("io_uring queue initialized successfully.\n");

    // Write a test file using io_uring
    const char *path = "/tmp/liburing_test.txt";
    const char *data = "Hello from liburing!\n";

    int fd = open(path, O_WRONLY | O_CREAT | O_TRUNC, 0644);
    if (fd < 0) {
        fmt::print("open failed: {}\n", strerror(errno));
        io_uring_queue_exit(&ring);
        return 1;
    }

    struct io_uring_sqe *sqe = io_uring_get_sqe(&ring);
    if (!sqe) {
        fmt::print("Failed to get SQE\n");
        close(fd);
        io_uring_queue_exit(&ring);
        return 1;
    }

    io_uring_prep_write(sqe, fd, data, strlen(data), 0);
    io_uring_submit(&ring);

    struct io_uring_cqe *cqe;
    ret = io_uring_wait_cqe(&ring, &cqe);
    if (ret < 0) {
        fmt::print("io_uring_wait_cqe failed: {}\n", strerror(-ret));
    } else {
        fmt::print("Write completed, bytes written: {}\n", cqe->res);
        io_uring_cqe_seen(&ring, cqe);
    }

    close(fd);
    io_uring_queue_exit(&ring);
    return 0;
}

