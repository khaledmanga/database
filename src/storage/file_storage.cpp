#include "file_storage.hpp"

#include <fcntl.h>
#include <unistd.h>

ssize_t readFile(const char *path, void *buffer, size_t size, off_t offset) {
  int file_fd = open(path, O_RDONLY, 0644);
  if (file_fd < 0) {
    return -1;
  }
  const ssize_t bytes_read = pread(file_fd, buffer, size, offset);
  close(file_fd);
  return bytes_read;
}

ssize_t writeFile(const char *path, const void *buffer, size_t size, off_t offset) {
  int file_fd = open(path, O_WRONLY | O_CREAT, 0644);
  if (file_fd < 0) {
    return -1;
  }
  const ssize_t bytes_written = pwrite(file_fd, buffer, size, offset);
  close(file_fd);
  return bytes_written;
}