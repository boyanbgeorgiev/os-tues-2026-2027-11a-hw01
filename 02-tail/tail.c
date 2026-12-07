#include <errno.h>
#include <fcntl.h>
#include <stdio.h>
#include <string.h>
#include <unistd.h>

void print_text(const char *text) {
  fwrite(text, 1, strlen(text), stderr);
  }
void print_error (const char *program, const char *before, const char *name, const char *after, int err){
print_text(program);
print_text(before);
print_text(name);
print_text(after);
print_text(strerror(err));
print_text("\n");
}

int write_all(const char *data, size_t len) {
size_t done = 0;
while (done < len) {
 ssize_t written = write(1, &data[done], len - done);
 if (written == -1) {
 return -1;
 }
 done += written;
 }
 return 0;
 }
 off_t find_start(int fd) {
  off_t size = lseek(fd, 0, SEEK_END);
  if (size == -1) {
    return -1;
  }
  int lines = 0;
  for (off_t pos = size - 2; pos >= 0; pos--) {
    if (lseek(fd, pos, SEEK_SET) == -1) {
      return -1;
    }
    char c;
    ssize_t got = read(fd, &c, 1);
    if (got == -1) {
      return -1;
    }
    if (got == 1 && c == '\n') {
      lines++;
      if (lines == 10) {
        return pos + 1;
      }
    }
  }
  return 0;
}
 int copy_file(const char *program, const char *name, int fd) {
   off_t start = find_start(fd);
  if (start != -1) {
    start = lseek(fd, start, SEEK_SET);
  }
  if (start == -1) {
    print_error(program, ": error reading '", name, "': ", errno);
    return -1;
  }
  char buffer[4096];
  ssize_t count = read(fd, buffer, 4096);
  while (count > 0) {
    if (write_all(buffer, count) == -1) {
      print_error(program, ": error writing '", "standard output", "': ", errno);
      return -1;
    }
    count = read(fd, buffer, 4096);
  }
  if (count == -1) {
    print_error(program, ": error reading '", name, "': ", errno);
    return -1;
  }
  return 0;
}

int main(int argc, char const *argv[]){
  int status = 0;
  for (int i = 1; i<argc; i++) {
  int fd = open(argv[i], O_RDONLY);
  if (fd == -1) {
    print_error(argv[0], ": cannot open '", argv[i], "' for reading: ", errno);
    status = 1;
    continue;
    }
      if (copy_file(argv[0], argv[i], fd) == -1) {
    status = 1;
  }
     if (close(fd) == -1) {
    print_error(argv[0], ": error closing '", argv[i], "': ", errno);
    status = 1;
  }
  }
  return status;
}
  