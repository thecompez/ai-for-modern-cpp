#include <cerrno>
#include <chrono>
#include <cstddef>
#include <string>

#include <fcntl.h>
#include <sys/resource.h>
#include <sys/wait.h>
#include <unistd.h>

int main(int argc, char** argv)
{
    if (argc < 3) return 2;
    const auto started = std::chrono::steady_clock::now();
    const pid_t child = ::fork();
    if (child < 0) return 2;
    if (child == 0) {
        ::execvp(argv[2], argv + 2);
        ::_exit(127);
    }

    int status{};
    rusage resource{};
    pid_t waited{};
    do {
        waited = ::wait4(child, &status, 0, &resource);
    } while (waited < 0 && errno == EINTR);
    if (waited != child) return 2;

    const auto micros = std::chrono::duration_cast<std::chrono::microseconds>(std::chrono::steady_clock::now() - started).count();
    std::string record = std::to_string(resource.ru_maxrss) + "|" + std::to_string(micros) + "|";
    for (int index = 2; index < argc; ++index) {
        record += argv[index];
        record += index + 1 == argc ? '\n' : ' ';
    }

    // One append write keeps concurrent compiler records from interleaving.
    const int file = ::open(argv[1], O_WRONLY | O_CREAT | O_APPEND, 0600);
    if (file < 0) return 2;
    const ssize_t written = ::write(file, record.data(), record.size());
    const int closed = ::close(file);
    if (written < 0 || static_cast<std::size_t>(written) != record.size() || closed != 0) return 2;
    if (WIFEXITED(status)) return WEXITSTATUS(status);
    return WIFSIGNALED(status) ? 128 + WTERMSIG(status) : 2;
}
