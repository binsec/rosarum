#include <stdlib.h>
#include <unistd.h>
#include <stdio.h>
#include <stdbool.h>
#include <sys/types.h>
#include <string.h>
#include <sys/socket.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <pthread.h>
#include <signal.h>
#include <dlfcn.h>
#include <errno.h>
#include <poll.h>

#define UNUSED               __attribute__((unused))
#define ENV_UID              "DECHANGEUSER_EMULATED_UID"
#define ENV_GID              "DECHANGEUSER_EMULATED_GID"
#define ENV_BLOCK_SETUID     "DECHANGEUSER_EMULATE_SETUID_DENIED"

bool fixedUID;
uid_t emulatedUID;
bool fixedGID;
gid_t emulatedGID;
bool blockSetuid;

int (*original_close)(int);
int (*original_dup2)(int, int);
FILE* (*original_fdopen)(int, const char*);

__attribute__((constructor)) void harness()
{
    // Sockets emulation (Based on Preeny (https://github.com/zardus/preeny))

    original_close = dlsym(RTLD_NEXT, "close");
    original_dup2 = dlsym(RTLD_NEXT, "dup2");
    original_fdopen = dlsym(RTLD_NEXT, "fdopen");

    // Cyrus IMAPd Harness

    setenv("CYRUS_SERVICE", "imapd", 1);
    setenv("CYRUS_ID", "0", 1);

    if (original_dup2(0, 4) == -1) // LISTEN_FD
    {
        perror("Unable to dup2(0, LISTEN_FD = 4): ");
        exit(1);
    }

    if (original_dup2(0, 3) == -1) // STATUS_FD
    {
        perror("Unable to dup2(0, STATUS_FD = 3): ");
        exit(1);
    }

    // DeChangeUser

    char* envUID = getenv(ENV_UID);
    char* envGID = getenv(ENV_GID);
    char* envEmulateSetuidDenied = getenv(ENV_BLOCK_SETUID);

    if (envUID == NULL)
    {
        fixedUID = false;
        emulatedUID = 0;
    }
    else
    {
        fixedUID = true;
        emulatedUID = atoi(envUID);
    }

    if (envGID == NULL)
    {
        fixedGID = false;
        emulatedGID = 0;
    }
    else
    {
        fixedGID = true;
        emulatedGID = atoi(envGID);
    }

    envEmulateSetuidDenied = getenv(ENV_BLOCK_SETUID);

    if ((envEmulateSetuidDenied != NULL) && (atoi(envEmulateSetuidDenied) == 1))
    {
        blockSetuid = true;
    }
    else
    {
        blockSetuid = false;
    }
}

#pragma region DeChangeUser

int setuid(uid_t uid)
{
    int result;

    if ((blockSetuid == false) || (uid == emulatedUID))
    {
        result = 0;
    }
    else
    {
        result = -1;
    }

    if ((result == 0) && (fixedUID == false))
    {
        emulatedUID = uid;
    }

    return result;
}

uid_t getuid()
{
    return emulatedUID;
}

int setgid(gid_t gid)
{
    if (fixedGID == false)
    {
        emulatedGID = gid;
    }

    return 0;
}

gid_t getgid()
{
    return emulatedGID;
}

int seteuid(uid_t uid)
{
    int result;

    if ((blockSetuid == false) || (uid == emulatedUID))
    {
        result = 0;
    }
    else
    {
        result = -1;
    }

    if ((result == 0) && (fixedUID == false))
    {
        emulatedUID = uid;
    }

    return result;
}

uid_t geteuid()
{
    return emulatedUID;
}

int setegid(gid_t gid)
{
    if (fixedGID == false)
    {
        emulatedGID = gid;
    }

    return 0;
}

#pragma endregion

#pragma region Sockets emulation (Based on Preeny (https://github.com/zardus/preeny))

int close(int sockfd)
{
    if (sockfd <= 2)
    {
        fprintf(stderr, "Info: Disabling close on %d\n", sockfd);

        return 0;
    }
    else
    {
        return original_close(sockfd);
    }
}

int dup2(int old, int new)
{
    if (new <= 2)
    {
        fprintf(stderr, "Info: Disabling dup from %d to %d\n", old, new);

        return 0;
    }
    else
    {
        return original_dup2(old, new);
    }
}

int accept(int sockfd, struct sockaddr *addr, UNUSED socklen_t *addrlen)
{
    if (addr != NULL)
    {
        addr->sa_family = AF_INET;
    }

    fprintf(stderr, "Info: Emulating accept on %d\n", sockfd);

    return 0;
}

int bind(UNUSED int sockfd, const struct sockaddr *addr, UNUSED socklen_t addrlen)
{
    fprintf(stderr, "Info: Emulating bind on port %d\n", ntohs(((struct sockaddr_in *)addr)->sin_port));

    return 0;
}

int listen(UNUSED int sockfd, UNUSED int backlog)
{
    return 0;
}

int getsockopt(UNUSED int fd, UNUSED int level, UNUSED int optname, UNUSED void *restrict optval, UNUSED socklen_t *restrict optlen)
{
    return 0;
}

int setsockopt(UNUSED int sockfd, UNUSED int level, UNUSED int optid, UNUSED const void *optdata, UNUSED socklen_t optdatalen)
{
    return 0;
}

int getsockname(UNUSED int sockfd, struct sockaddr *addr, socklen_t *addrlen)
{
    if (addr != NULL)
    {
        fprintf(stderr, "info: Emulating getsockname\n");
        struct sockaddr_in target;
        socklen_t copylen = sizeof(target);

        if (*addrlen < sizeof(target))
        {
            copylen = *addrlen;
        }

        target.sin_family = AF_INET;
        target.sin_addr.s_addr = inet_addr("127.0.0.1");
        target.sin_port = htons(8000);

        memcpy(addr, &target, copylen);
        *addrlen = copylen;
    }

    return 0;
}

ssize_t recv(UNUSED int sockfd, void *buf, size_t len, UNUSED int flags)
{
  fprintf(stderr, "info: Emulating recv\n");

  return read(0, buf, len);
}

ssize_t recvfrom(int sockfd, void *buf, size_t len, int flags, UNUSED struct sockaddr *src_addr, UNUSED socklen_t *addrlen)
{
    fprintf(stderr, "info: Emulating recvfrom\n");

    return recv(sockfd, buf, len, flags);
}

ssize_t recvmsg(int sockfd, struct msghdr *msg, int flags)
{
    fprintf(stderr, "info: Emulating recvmsg\n");

    return recv(sockfd, msg->msg_iov->iov_base, msg->msg_iov->iov_len, flags);
}

int getpeername(UNUSED int sockfd, UNUSED struct sockaddr *addr, UNUSED socklen_t *addrlen)
{
    fprintf(stderr, "info: Emulating getpeername\n");

    return 0;
}

FILE *fdopen(int fd, const char *mode)
{
    fprintf(stderr, "info: Emulating fdopen\n");

    switch (fd)
    {
        case 0:
            return stdin;
        case 1:
            return stdout;
        case 2:
            return stderr;
        default:
            return original_fdopen(fd, mode);
    }
}

#pragma endregion