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

int main(int argc, char const *argv[]){
  int status = 0;
  for (int i = 1; i<argc; i++) {
  int fd = open(argv[i], O_RDONLY);
  if (fd == -1) {
    print_error(argv[0], ": cannot open '", argv[i], "' for reading: ", errno);
    status = 1;
    continue;
    }
     if (close(fd) == -1) {
    print_error(argv[0], ": error closing '", argv[i], "': ", errno);
    status = 1;
  }
  }
  return status;
}
  