#include <unistd.h>

int main(void) {
    static const char message[] = "Hello, Everyone.\n";
    (void)write(STDOUT_FILENO, message, sizeof(message) - 1);

    for (;;) {
        (void)pause();
    }
}
