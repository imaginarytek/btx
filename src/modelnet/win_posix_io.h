// Copyright (c) 2026 The BTX developers
// Distributed under the MIT software license, see the accompanying
// file COPYING or https://opensource.org/license/mit/.

#ifndef BITCOIN_MODELNET_WIN_POSIX_IO_H
#define BITCOIN_MODELNET_WIN_POSIX_IO_H

#include <fcntl.h>
#include <cstddef>
#ifdef _WIN32
#include <io.h>
#include <limits.h>
#include <winsock2.h>
#else
#include <sys/types.h>
#include <unistd.h>
#endif

namespace modelnet {

inline int ModelOpen(const char* path, int flags, int mode = 0)
{
#ifdef _WIN32
    return ::_open(path, flags | _O_BINARY, mode != 0 ? mode : (_S_IREAD | _S_IWRITE));
#else
    return ::open(path, flags, mode);
#endif
}

#ifdef _WIN32
inline int ModelOpen(const wchar_t* path, int flags, int mode = 0)
{
    return ::_wopen(path, flags | _O_BINARY, mode != 0 ? mode : (_S_IREAD | _S_IWRITE));
}
#endif

inline int ModelCloseFile(int fd)
{
#ifdef _WIN32
    return ::_close(fd);
#else
    return ::close(fd);
#endif
}

inline int ModelCloseSock(int fd)
{
#ifdef _WIN32
    return ::closesocket(static_cast<SOCKET>(fd));
#else
    return ::close(fd);
#endif
}

#ifdef _WIN32
inline int ModelWrite(int fd, const void* buf, size_t n)
{
    // _write takes unsigned int. Cap a single call so a larger request is a
    // short write the caller can continue, not a truncated length.
    const unsigned int chunk = n > static_cast<size_t>(UINT_MAX) ? UINT_MAX : static_cast<unsigned int>(n);
    return ::_write(fd, buf, chunk);
}

inline int ModelRead(int fd, void* buf, size_t n)
{
    const unsigned int chunk = n > static_cast<size_t>(UINT_MAX) ? UINT_MAX : static_cast<unsigned int>(n);
    return ::_read(fd, buf, chunk);
}
#else
inline ssize_t ModelWrite(int fd, const void* buf, size_t n)
{
    return ::write(fd, buf, n);
}

inline ssize_t ModelRead(int fd, void* buf, size_t n)
{
    return ::read(fd, buf, n);
}
#endif

inline int ModelUnlink(const char* path)
{
#ifdef _WIN32
    return ::_unlink(path);
#else
    return ::unlink(path);
#endif
}

#ifdef _WIN32
inline int ModelUnlink(const wchar_t* path)
{
    return ::_wunlink(path);
}
#endif

} // namespace modelnet

#endif // BITCOIN_MODELNET_WIN_POSIX_IO_H
